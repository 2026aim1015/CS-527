#ifndef MEMORY_H
#define MEMORY_H

extern char Instruction[256];
extern char Data[4096];

void initialise(const char *prog_file, const char *data_file);
void finalize(const char *data_file);

#endif