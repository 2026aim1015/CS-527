#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "compiler.h"

#define MAX_LABELS 100
#define MAX_LINE 256

typedef struct 
{
    char name[64];
    int instruction_index;
} Label;

static Label labels[MAX_LABELS];
static int la_count = 0;

static void trim(char *s) 
{
    char *p = s;
    int l = strlen(p);
    while(l > 0 && isspace((unsigned char)p[l-1])) 
        p[--l] = 0;
    while(*p && isspace((unsigned char)*p)) 
        p++;
    memmove(s, p, strlen(p) + 1);
}

static int parse_reg(const char *s) 
{
    if (s[0] == 'v' || s[0] == 'V' || s[0] == 'x' || s[0] == 'X') 
        return atoi(s + 1);
    return atoi(s);
}

static int is_vector(const char *s) 
{
    return (s[0] == 'v' || s[0] == 'V');
}

static int get_branch_opcode(const char *cond) 
{
    if (strcasecmp(cond, "EQ") == 0) 
        return 0x10;
    if (strcasecmp(cond, "NE") == 0) 
        return 0x11;
    if (strcasecmp(cond, "CS") == 0 || strcasecmp(cond, "HS") == 0) 
        return 0x12;
    if (strcasecmp(cond, "CC") == 0 || strcasecmp(cond, "LO") == 0) 
        return 0x13;
    if (strcasecmp(cond, "MI") == 0) 
        return 0x14;
    if (strcasecmp(cond, "PL") == 0) 
        return 0x15;
    if (strcasecmp(cond, "VS") == 0) 
        return 0x16;
    if (strcasecmp(cond, "VC") == 0) 
        return 0x17;
    if (strcasecmp(cond, "HI") == 0) 
        return 0x18;
    if (strcasecmp(cond, "LS") == 0) 
        return 0x19;
    if (strcasecmp(cond, "GE") == 0) 
        return 0x1A;
    if (strcasecmp(cond, "LT") == 0) 
        return 0x1B;
    if (strcasecmp(cond, "GT") == 0) 
        return 0x1C;
    if (strcasecmp(cond, "LE") == 0) 
        return 0x1D;
    if (strcasecmp(cond, "AL") == 0) 
        return 0x1E;
    return 0x1E;
}

void compile(const char *input_filename) 
{
    FILE *fp = fopen(input_filename, "r");
    if (!fp) 
    {
        perror("Error opening assembly program file");
        exit(1);
    }
    char line[MAX_LINE];
    la_count = 0;
    int instr_index = 0;

    while (fgets(line, sizeof(line), fp)) 
    {
        char *pct = strchr(line, '%');
        if (pct) 
            *pct = '\0';
        trim(line);
        if (strlen(line) == 0) 
            continue;
        if (line[0] == '.') 
        {
            strncpy(labels[la_count].name, line, 63);
            labels[la_count].name[63] = '\0';
            labels[la_count].instruction_index = instr_index;
            la_count++;
        } 
        else 
        {
            instr_index++;
        }
    }

    rewind(fp);
    FILE *out = fopen("fir_filter.byte", "w");
    if(!out) 
    {
        perror("Error creating program.byte");
        fclose(fp);
        exit(1);
    }

    int current_instr = 0;

    while (fgets(line, sizeof(line), fp)) 
    {
        char *pct = strchr(line, '%');
        if (pct) 
            *pct = '\0';
        trim(line);
        if (strlen(line) == 0 || line[0] == '.') 
            continue;

        unsigned char opcode = 0, dest = 0, src1 = 0, src2 = 0;

        if (strncasecmp(line, "Read", 4) == 0) 
        {
            char reg_str[32];
            int addr;
            sscanf(line + 4, "%s %d", reg_str, &addr);
            opcode = 0x0C;
            dest = parse_reg(reg_str);
            src1 = 0;
            src2 = addr & 0xFF;

        } 

        else if (strncasecmp(line, "Write", 5) == 0) 
        {
            char reg_str[32];
            int addr;
            sscanf(line + 5, "%s %d", reg_str, &addr);
            opcode = 0x0E;
            dest = parse_reg(reg_str);
            src1 = 0;
            src2 = addr & 0xFF;
        } 
    
        else if (line[0] == 'B' || line[0] == 'b') 
        {
            char cond[10] = {0}, lbl[64] = {0};
            sscanf(line, "%s %s", cond, lbl);
            opcode = get_branch_opcode(cond + 1);
            dest = 0;
            src1 = 0;

            int target_idx = -1;
            for (int i = 0; i < la_count; i++) 
            {
                if (strcmp(labels[i].name, lbl) == 0) 
                {
                    target_idx = labels[i].instruction_index;
                    break;
                }
            }
            int offset = target_idx - current_instr;
            src2 = (unsigned char)(offset & 0xFF);
        } 

        else 
        {
            char left[64] = {0}, right[128] = {0};
            char *eq = strchr(line, '=');
            if (eq) {
                *eq = '\0';
                strcpy(left, line);
                strcpy(right, eq + 1);
                trim(left);
                trim(right);

                if (left[0] == '[') 
                {
                    left[strlen(left) - 1] = '\0';
                    dest = parse_reg(left + 1);
                    src1 = 0;
                    src2 = parse_reg(right);
                    opcode = is_vector(right) ? 0x26 : 0x06;
                }
                else if (right[0] == '[') 
                {
                    dest = parse_reg(left);
                    right[strlen(right) - 1] = '\0';
                    src1 = 0;
                    if (right[1] == 'x' || right[1] == 'X') 
                    {
                        src2 = parse_reg(right + 1);
                        opcode = is_vector(left) ? 0x25 : 0x05;
                    } 
                    else
                    {
                        src2 = atoi(right + 1) & 0xFF;
                        opcode = is_vector(left) ? 0x2C : 0x0C;
                    }
                }
                else if (strchr(right, '+') == NULL && strchr(right, '-') == NULL &&
                         strchr(right, '*') == NULL && strchr(right, '/') == NULL) 
                {
                    dest = parse_reg(left);
                    src1 = 0;
                    src2 = atoi(right) & 0xFF;
                    opcode = 0x0F;
                }
                else 
                {
                    dest = parse_reg(left);
                    char op1[32] = {0}, op2[32] = {0}, op_char = 0;
                    if (sscanf(right, "%s %c %s", op1, &op_char, op2) == 3) 
                    {
                        src1 = parse_reg(op1);
                        int vec_flag = is_vector(left) || is_vector(op1);
                        int is_const = (!is_vector(op2) && op2[0] != 'x' && op2[0] != 'X');
                        int val2 = is_const ? atoi(op2) : parse_reg(op2);
                        src2 = val2 & 0xFF;

                        if (vec_flag) 
                        {
                            switch (op_char) 
                            {
                                case '+': 
                                    opcode = is_const ? 0x29 : 0x21; 
                                    break;
                                case '-': 
                                    opcode = is_const ? 0x2A : 0x22; 
                                    break;
                                case '*': 
                                opcode = is_const ? 0x2B : 0x23; 
                                break;
                            }
                        } 
                        else 
                        {
                            switch (op_char) 
                            {
                                case '+':
                                    opcode = is_const ? 0x09 : 0x01; 
                                    break;
                                case '-': 
                                    opcode = is_const ? 0x0A : 0x02; 
                                    break;
                                case '*': 
                                    opcode = is_const ? 0x0B : 0x03; 
                                    break;
                                case '/': 
                                    opcode = is_const ? 0x0C : 0x04; 
                                    break;
                            }
                        }
                    }
                }
            }
        }

        fprintf(out, "%02X %02X %02X %02X\n", opcode, dest, src1, src2);
        current_instr++;
    }

    fclose(fp);
    fclose(out);
}