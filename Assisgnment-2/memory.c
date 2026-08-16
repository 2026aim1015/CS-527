#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memory.h"

char Instruction[256];
char Data[4096];

void initialise(void) 
{
    memset(Instruction, 0, sizeof(Instruction));
    memset(Data, 0, sizeof(Data));

    FILE *fprog = fopen("program.byte", "r");
    if(fprog) 
    {
        int idx = 0;
        unsigned int b0, b1, b2, b3;
        while (fscanf(fprog, "%x %x %x %x", &b0, &b1, &b2, &b3) == 4 && idx < 256) 
        {
            Instruction[idx++] = (char)b0;
            Instruction[idx++] = (char)b1;
            Instruction[idx++] = (char)b2;
            Instruction[idx++] = (char)b3;
        }
        fclose(fprog);
    }
    FILE *fdata = fopen("data.byte", "r");
    if(fdata) 
    {
        int idx = 0;
        unsigned int b0, b1, b2, b3;
        while(fscanf(fdata, "%x %x %x %x", &b0, &b1, &b2, &b3) == 4 && idx < 4096) 
        {
            Data[idx++] = (char)b0;
            Data[idx++] = (char)b1;
            Data[idx++] = (char)b2;
            Data[idx++] = (char)b3;
        }
        fclose(fdata);
    }
}

void finalize(void) 
    {
        FILE *fdata = fopen("data.byte", "w");
        if(!fdata) return;

        for(int i = 0; i < 4096; i += 4) 
        {
            fprintf(fdata, "%02X %02X %02X %02X\n",
                    (unsigned char)Data[i],
                    (unsigned char)Data[i+1],
                    (unsigned char)Data[i+2],
                    (unsigned char)Data[i+3]);
        }
        fclose(fdata);
    }