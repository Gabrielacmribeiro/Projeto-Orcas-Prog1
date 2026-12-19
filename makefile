CC = gcc
CFLAGS = -Wall -Wextra -g3
OBJS = main.o csv.o ficheiro.o
TARGET = output/main.exe

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

main.o: main.c csv.h ficheiro.h structs.h
	$(CC) $(CFLAGS) -c main.c -o main.o

csv.o: csv.c csv.h structs.h
	$(CC) $(CFLAGS) -c csv.c -o csv.o

ficheiro.o: ficheiro.c ficheiro.h structs.h
	$(CC) $(CFLAGS) -c ficheiro.c -o ficheiro.o

clean:
	-del /Q *.o output\main.exe