#ifndef ENTRADAS_H
#define ENTRADAS_H

#include "structs.h"
#include <limits.h>
#include <stddef.h>

#define LAT_MIN   -90.0
#define LAT_MAX    90.0
#define LON_MIN  -180.0
#define LON_MAX   180.0
#define PROF_MIN    0.0
#define PROF_MAX  100000.0
#define ANO_MIN   1800
#define ANO_MAX   2200
#define TAM_LINHA 256

/* Tira espaços e tabs  */
void removeTab(char *s);

/* Converte string para inteiro  */
int strToInt(const char *s, int min, int max, int *valor);

/* Confere se está no modelo correto */
int validarData(const char *s, char *saida);

/* Lê uma linha e valida */
int lerLinha(char *buf, int tam);

/* Pede um inteiro válido até acertar */
int lerInteiro(const char *msg, int min, int max, int *valor);

/* Pede uma data válida até acertar */
int ler_data(const char *msg, char *dest);

/* Lê resposta de sim/não 1 sim 0 não */
int lerDecisao(const char *msg, int *resposta);

/* Copia e apara src para dst */
int copiarAparado(const char *src, char *dst, size_t tam);

/* Devolve 1 se os n primeiros caracteres forem dígitos */
int soDigitos(const char *s, int n);

/* Converte n dígitos já validados para inteiro */
int digitosParaInt(const char *s, int n);

#endif