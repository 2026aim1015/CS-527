#include<stdio.h>
#include<string.h>
#include "compiler.h"
#define SIZE 256

void compile()
{
    int op,d_reg,r1,r2;
    char operation;
    char inst[SIZE];
    FILE *prog_ptr = fopen("program.txt","r");
    FILE *code_ptr = fopen("program.byte","w");
    if (prog_ptr==NULL)
    {
        printf("could not open program file");
        return;
    }
    if(code_ptr==NULL)
    {
        printf("program.byte file is not created");
        return;
    }
    
    while(fgets(inst,sizeof(inst),prog_ptr))
    {
        if(sscanf(inst,"Read x%d, %d",&d_reg,&r1)==2)
        {
            op=5;
            fprintf(code_ptr,"%d %d %d %d\n",op,d_reg,r1,0);
        }
        else if(sscanf(inst,"Write x%d, %d",&d_reg,&r1)==2)
        {
            op=6;
            fprintf(code_ptr,"%d %d %d %d\n",op,d_reg,r1,0);
        }
        else if(sscanf(inst,"x%d = %d",&d_reg,&r1)==2)
        {
            op=7;
            fprintf(code_ptr,"%d %d %d %d\n",op,d_reg,r1,0);
        }
        else if(sscanf(inst,"x%d = x%d %c x%d",&d_reg,&r1,&operation,&r2)==4)
        {
            switch (operation)
            {
            case '+':
                op=1;
                break;
            case '-':
                op=2;
                break;
            case '*':
                op=3;
                break;
            case '/':
                op=4;
                break;
            default:
                printf("Enter valid operator");
                break;
            }
            fprintf(code_ptr,"%d %d %d %d\n",op,d_reg,r1,r2);
        }
    
    }
    fprintf(code_ptr,"0 0 0 0\n");
    fclose(prog_ptr);
    fclose(code_ptr);
}
