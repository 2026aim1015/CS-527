#include <stdio.h>
#include <stdint.h>
#include "processor.h"
#include "memory.h"

int Register[256];
int VectorRegister[32][8];
int PC = 0, opcode = 0, dest = 0, src1 = 0, src2 = 0;
int end_of_simulation = 0;
int Z = 0, N = 0, C = 0, V = 0;

void reset(void) 
{
    for (int i = 0; i < 256; i++)   
        Register[i] = 0;
    for (int i = 0; i < 32; i++) 
    {
        for (int j = 0; j < 8; j++) VectorRegister[i][j] = 0;
    }
    PC = 0;
    end_of_simulation = 0;
    Z = 0; 
    N = 0;
    C = 0; 
    V = 0;
}

void fetch(void) 
{
    opcode = (unsigned char)Instruction[PC];
    dest   = (unsigned char)Instruction[PC + 1];
    src1   = (unsigned char)Instruction[PC + 2];
    src2   = (unsigned char)Instruction[PC + 3];
}

void decode(void) {}

static void update_add_flags(uint32_t op1, uint32_t op2, uint32_t res) 
{
    Z = (res == 0) ? 1 : 0;
    N = ((res >> 31) & 1) ? 1 : 0;
    C = (res < op1) ? 1 : 0;
    int s1 = (op1 >> 31) & 1, s2 = (op2 >> 31) & 1, sr = (res >> 31) & 1;
    V = (s1 == s2 && sr != s1) ? 1 : 0;
}

static void update_sub_flags(uint32_t op1, uint32_t op2, uint32_t res) 
{
    Z = (res == 0) ? 1 : 0;
    N = ((res >> 31) & 1) ? 1 : 0;
    C = (op1 >= op2) ? 1 : 0;
    int s1 = (op1 >> 31) & 1, s2 = (op2 >> 31) & 1, sr = (res >> 31) & 1;
    V = (s1 != s2 && sr == s2) ? 1 : 0;
}

static int check_condition(int cond) 
{
    switch (cond) 
    {
        case 0x0: 
            return Z == 1;
        case 0x1: 
            return Z == 0;
        case 0x2: 
            return C == 1;
        case 0x3:
            return C == 0;
        case 0x4: 
            return N == 1;
        case 0x5: 
            return N == 0;
        case 0x6: 
            return V == 1;
        case 0x7: 
            return V == 0;
        case 0x8: 
            return (C == 1 && Z == 0);
        case 0x9: 
            return (C == 0 || Z == 1);
        case 0xA: 
            return N == V;
        case 0xB: 
            return N != V;
        case 0xC: 
            return (Z == 0 && N == V);
        case 0xD: 
            return (Z == 1 || N != V);
        case 0xE: 
            return 1;
        default: 
            return 0;
    }
}

void execute(void) {
    if (opcode == 0x00 || PC >= 256) 
    {
        end_of_simulation = 1;
        return;
    }

    uint32_t val1 = (uint32_t)Register[src1];
    uint32_t val2_var = (uint32_t)Register[src2];
    uint32_t val2_imm = (uint32_t)src2;
    uint32_t res = 0;

    switch (opcode) {
        
        case 0x01: 
            res = val1 + val2_var; 
            Register[dest] = (int)res; 
            update_add_flags(val1, val2_var, res); 
            PC += 4; 
            break;

        case 0x09: 
            res = val1 + val2_imm; 
            Register[dest] = (int)res; 
            update_add_flags(val1, val2_imm, res); 
            PC += 4; 
            break;

        case 0x02:
            res = val1 - val2_var; 
            Register[dest] = (int)res; 
            update_sub_flags(val1, val2_var, res); 
            PC += 4; 
            break;

        case 0x0A: 
            res = val1 - val2_imm; 
            Register[dest] = (int)res; 
            update_sub_flags(val1, val2_imm, res); 
            PC += 4; 
            break;

        case 0x03: 
            Register[dest] = Register[src1] * Register[src2]; 
            PC += 4; 
            break;

        case 0x0B:
            Register[dest] = Register[src1] * src2; 
            PC += 4; 
            break;

        case 0x04: 
        if (Register[src2]) 
            Register[dest] = Register[src1] / Register[src2];
            PC += 4;
            break;

        case 0x0C: 
            if (src1 != 0)
            { 
                Register[dest] = Register[src1] / src2; 
            }
            else 
            {
                int addr = src2;
                Register[dest] = (int)((unsigned char)Data[addr] | ((unsigned char)Data[addr+1] << 8) |
                                      ((unsigned char)Data[addr+2] << 16) | ((unsigned char)Data[addr+3] << 24));
            }
            PC += 4; 
            break;

       
        case 0x05: 
        {
            int addr = Register[src2];
            Register[dest] = (int)((unsigned char)Data[addr] | ((unsigned char)Data[addr+1] << 8) |
                                  ((unsigned char)Data[addr+2] << 16) | ((unsigned char)Data[addr+3] << 24));
            PC += 4; 
            break;
        }

        case 0x06: 
        {
            int addr = Register[dest];
            int val = Register[src2];
            Data[addr] = val & 0xFF; 
            Data[addr+1] = (val >> 8) & 0xFF;
            Data[addr+2] = (val >> 16) & 0xFF; 
            Data[addr+3] = (val >> 24) & 0xFF;
            PC += 4; break;
        }

        case 0x0E: 
        {
            int addr = src2; 
            int val = Register[dest];
            Data[addr] = val & 0xFF; 
            Data[addr+1] = (val >> 8) & 0xFF;
            Data[addr+2] = (val >> 16) & 0xFF;
            Data[addr+3] = (val >> 24) & 0xFF;
            PC += 4; break;
        }

        case 0x07: 
        case 0x0F: 
            Register[dest] = src2; 
            PC += 4; 
            break;

        case 0x21:
        for(int i=0; i<8; i++) 
            VectorRegister[dest][i] = VectorRegister[src1][i] + VectorRegister[src2][i]; 
            PC += 4; 
            break;

        case 0x29:
        for(int i=0; i<8; i++)
            VectorRegister[dest][i] = VectorRegister[src1][i] + src2; 
            PC += 4; 
            break;

        case 0x22: 
        for(int i=0; i<8; i++) 
            VectorRegister[dest][i] = VectorRegister[src1][i] - VectorRegister[src2][i];
            PC += 4; 
            break;

        case 0x2A:
         for(int i=0; i<8; i++)
            VectorRegister[dest][i] = VectorRegister[src1][i] - src2;
            PC += 4;
            break;

        case 0x23: 
        for(int i=0; i<8; i++) 
            VectorRegister[dest][i] = VectorRegister[src1][i] * VectorRegister[src2][i]; 
            PC += 4; 
            break;

        case 0x2B: 
        for(int i=0; i<8; i++) 
            VectorRegister[dest][i] = VectorRegister[src1][i] * Register[src2];
            PC += 4; 
            break;

        case 0x25: { 
            int addr = Register[src2];
            for (int i = 0; i < 8; i++, addr += 4) {
                VectorRegister[dest][i] = (int)((unsigned char)Data[addr] | ((unsigned char)Data[addr+1] << 8) |
                                                ((unsigned char)Data[addr+2] << 16) | ((unsigned char)Data[addr+3] << 24));
            }
            PC += 4; break;
        }
        case 0x2C: { 
            int addr = src2;
            for (int i = 0; i < 8; i++, addr += 4) {
                VectorRegister[dest][i] = (int)((unsigned char)Data[addr] | ((unsigned char)Data[addr+1] << 8) |
                                                ((unsigned char)Data[addr+2] << 16) | ((unsigned char)Data[addr+3] << 24));
            }
            PC += 4; break;
        }
        case 0x26: 
        { 
            int addr = Register[dest];
            for (int i = 0; i < 8; i++, addr += 4) 
            {
                int val = VectorRegister[src2][i];
                Data[addr]   = val & 0xFF;
                Data[addr+1] = (val >> 8) & 0xFF;
                Data[addr+2] = (val >> 16) & 0xFF;
                Data[addr+3] = (val >> 24) & 0xFF;
            }
            PC += 4; 
            break;
        }

        default:
            if(opcode >= 0x10 && opcode <= 0x1E) 
            {
                int cond = opcode - 0x10;
                if(check_condition(cond)) 
                {
                    int8_t offset_inst = (int8_t)src2;
                    PC = PC + (offset_inst * 4);
                } 
                else 
                {
                    PC += 4;
                }
            } 
            else 
            {
                PC += 4;
            }
            break;
    }
}