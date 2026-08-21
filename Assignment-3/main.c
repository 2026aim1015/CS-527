#include <stdio.h>
#include <stdlib.h>
#include "compiler.h"
#include "memory.h"
#include "processor.h"

int main(int argc, char** argv) 
    {
    if (argc < 3) {
        printf("Usage: %s <program.txt> <data.byte>\n", argv[0]);
        return 1;
    }

    compile(argv[1]);
    initialise("program.byte", argv[2]);
    reset();

    while(!end_of_simulation) 
    {
        fetch();
        decode();
        execute();
    }

    finalize(argv[2]);
    printf("Simulation completed successfully.\n");
    return 0;
}