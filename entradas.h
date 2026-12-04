#ifndef ENTRADAS_H
#define ENTRADAS_H

#include "structs.h"
#include <limits.h>   

#define LAT_MIN   -90.0
#define LAT_MAX    90.0
#define LON_MIN  -180.0
#define LON_MAX   180.0
#define PROF_MIN    0.0
#define PROF_MAX  100000.0  
#define ANO_MIN   1800
#define ANO_MAX   2200
#define TAM_LINHA 256 

//Função pra remover os espaços na string
void removeTab(char *s);

//Função pra converter uma string para inteiro
int strToInt(const char *s, int min, int max, int *valor);

//Verifica modelo da data
int validarData(const char *s, char *saida);

//ler linhas do arquivo e armazenar no buffer
int lerLinha(char *buf, int tam);

//ler um número inteiro com validação 
int lerInteiro(const char *msg, int min, int max, int *valor);

//ler data com validação 
int ler_data(const char *msg, char *dest);

//le a decisão de sim ou não do usuário,1- sim, 0-não
int lerDecisao(const char *msg, int *resposta);


#endif