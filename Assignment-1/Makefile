CC = gcc
CFLAGS = -Wall -std=c11

TARGET = simulator.exe

OBJS = main.o compiler.o memory.o processor.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

main.o: main.c
	$(CC) $(CFLAGS) -c main.c

compiler.o: compiler.c
	$(CC) $(CFLAGS) -c compiler.c

memory.o: memory.c
	$(CC) $(CFLAGS) -c memory.c

processor.o: processor.c
	$(CC) $(CFLAGS) -c processor.c

run: $(TARGET)
	.\$(TARGET)

clean:
	del /Q *.o *.exe