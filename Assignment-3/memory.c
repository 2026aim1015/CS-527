#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memory.h"

char Instruction[256];
char Data[4096];

void initialise(const char *prog_file, const char *data_file) {
    memset(Instruction, 0, sizeof(Instruction));
    memset(Data, 0, sizeof(Data));

    FILE *fprog = fopen(prog_file, "r");
    if (fprog) {
        int idx = 0;
        unsigned int b0, b1, b2, b3;
        while (fscanf(fprog, "%x %x %x %x", &b0, &b1, &b2, &b3) == 4 && idx < 256) {
            Instruction[idx++] = (char)b0;
            Instruction[idx++] = (char)b1;
            Instruction[idx++] = (char)b2;
            Instruction[idx++] = (char)b3;
        }
        fclose(fprog);
    }

    FILE *fdata = fopen(data_file, "r");
    if (fdata) {
        int idx = 0;
        unsigned int b0, b1, b2, b3;
        while (fscanf(fdata, "%x %x %x %x", &b0, &b1, &b2, &b3) == 4 && idx < 4096) {
            Data[idx++] = (char)b0;
            Data[idx++] = (char)b1;
            Data[idx++] = (char)b2;
            Data[idx++] = (char)b3;
        }
        fclose(fdata);
    }
}

void finalize(const char *data_file) {
    FILE *fdata = fopen(data_file, "w");
    if (!fdata) return;

    for (int i = 0; i < 4096; i += 4) {
        fprintf(fdata, "%02X %02X %02X %02X\n",
                (unsigned char)Data[i],
                (unsigned char)Data[i+1],
                (unsigned char)Data[i+2],
                (unsigned char)Data[i+3]);
    }
    fclose(fdata);
}