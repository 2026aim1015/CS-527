#include<stdio.h>
#include<string.h>
#include "memory.h"

unsigned char Instruction[256];
unsigned char Data[256];

void initialize()
{
    int count=0;
    int val;
    for(int i = 0; i < 256; i++)
    {
        Instruction[i] = 0;
        Data[i] = 0;
    }

    FILE* inst_ptr =fopen("program.byte","r");
    if (inst_ptr==NULL)
    {
        printf("file program.byte is not found");
        return;
    }
    
    while(fscanf(inst_ptr," %d",&val)==1 && count<256)
    {
        Instruction[count]=val;
        count =count+1;
    }
    fclose(inst_ptr);

    FILE*  data_ptr=fopen("data.byte","r");
    if (data_ptr==NULL)
    {
        data_ptr = fopen("data.byte", "w");

    for (int i = 0; i < 256; i++)
    {
        fprintf(data_ptr, "%d\n", i + 1);  
    }

    fclose(data_ptr);

    data_ptr = fopen("data.byte", "r");
    }
    count=0;
    while(fscanf(data_ptr," %d",&val)==1 && count<256)
    {
        Data[count]=val;
        count++;
    }

    fclose(data_ptr);
}
void finalize()
{
    FILE* data_ptr = fopen("data.byte","w");
    if (data_ptr==NULL)
    {
        printf("data.byte is not found");
        return;
    }
    for (int i=0;i<256;i++)
    {
        fprintf(data_ptr,"%d\n",Data[i]);   
    }
    fclose(data_ptr);
}