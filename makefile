CC = gcc
CFLAGS = -Wall -Werror -pedantic -ansi
TARGET = main.exe

SRCS = main.c csv.c ficheiro.c entradas.c operations.c estatisticas.c filtros.c abb.c
OBJS = $(SRCS:.c=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

main.o: main.c csv.h ficheiro.h entradas.h operations.h estatisticas.h structs.h
	$(CC) $(CFLAGS) -c main.c -o main.o

csv.o: csv.c csv.h structs.h
	$(CC) $(CFLAGS) -c csv.c -o csv.o

ficheiro.o: ficheiro.c ficheiro.h structs.h
	$(CC) $(CFLAGS) -c ficheiro.c -o ficheiro.o

entradas.o: entradas.c entradas.h structs.h
	$(CC) $(CFLAGS) -c entradas.c -o entradas.o

operations.o: operations.c operations.h structs.h abb.h filtros.h
	$(CC) $(CFLAGS) -c operations.c -o operations.o

estatisticas.o: estatisticas.c estatisticas.h structs.h
	$(CC) $(CFLAGS) -c estatisticas.c -o estatisticas.o

filtros.o: filtros.c filtros.h structs.h
	$(CC) $(CFLAGS) -c filtros.c -o filtros.o

abb.o: abb.c abb.h structs.h filtros.h
	$(CC) $(CFLAGS) -c abb.c -o abb.o

clean:
	if exist *.o del /Q *.o
	if exist $(TARGET) del /Q $(TARGET)