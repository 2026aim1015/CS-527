CC = gcc
CFLAGS = -Wall -g

OBJS = main.o compiler.o memory.o processor.o

all: simulator

simulator: $(OBJS)
	$(CC) $(CFLAGS) -o simulator $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o simulator program.byte