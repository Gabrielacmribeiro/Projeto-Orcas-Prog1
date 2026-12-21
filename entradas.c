#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "entradas.h"

#define TAM_BUF 64


/* Copia e limpa espaços das pontas; devolve 0 se vier NULL ou não couber */
int copiarAparado(const char *src, char *dst, size_t tam)
{
    if (src == NULL || strlen(src) >= tam)
        return 0;
    strcpy(dst, src);
    removeTab(dst);
    return 1;
}

/* Confere se os primeiros caracteres são dígitos */
int soDigitos(const char *s, int n)
{
    int i;

    for (i = 0; i < n; i++)
        if (!isdigit((unsigned char)s[i]))
            return 0;
    return 1;
}

/* Converte dígitos já validados para inteiro */
int digitosParaInt(const char *s, int n)
{
    int i, v = 0;

    for (i = 0; i < n; i++)
        v = v * 10 + (s[i] - '0');
    return v;
}

/* Dias do mês contando anos bissextos  */
static int diasNoMes(int ano, int mes)
{
    static const int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (mes == 2 && ((ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0))
        return 29;
    return dias[mes - 1];
}

/* Funções prototipadas  */
void removeTab(char *s)
{
    char *ini = s;
    size_t n;

    while (*ini != '\0' && isspace((unsigned char)*ini))
        ini++;
    n = strlen(ini);
    while (n > 0 && isspace((unsigned char)ini[n - 1]))
        n--;
    memmove(s, ini, n);
    s[n] = '\0';
}

int strToInt(const char *s, int min, int max, int *valor)
{
    char buf[TAM_BUF];
    char *fim;
    long v;

    if (valor == NULL || !copiarAparado(s, buf, sizeof(buf)))
        return 0;
    if (buf[0] == '\0') /* Campo vazio  */
        return 0;
    errno = 0;
    v = strtol(buf, &fim, 10);
    if (errno == ERANGE || *fim != '\0') 
        return 0;
    if (v < (long)min || v > (long)max) 
        return 0;
    *valor = (int)v;
    return 1;
}

int validarData(const char *s, char *saida)
{
    char buf[TAM_BUF];
    int ano, mes, dia;

    if (saida == NULL || !copiarAparado(s, buf, sizeof(buf)))
        return 0;
    /* esperado AAAA-MM-DD */
    if (strlen(buf) != 10 || buf[4] != '-' || buf[7] != '-')
        return 0;
    if (!soDigitos(buf, 4) || !soDigitos(buf + 5, 2) || !soDigitos(buf + 8, 2))
        return 0;
    ano = digitosParaInt(buf, 4);
    mes = digitosParaInt(buf + 5, 2);
    dia = digitosParaInt(buf + 8, 2);
    if (ano < ANO_MIN || ano > ANO_MAX || mes < 1 || mes > 12)
        return 0;
    if (dia < 1 || dia > diasNoMes(ano, mes))
        return 0;
    strcpy(saida, buf);
    return 1;
}

int lerLinha(char *buf, int tam)
{
    size_t n;
    int c;

    if (fgets(buf, tam, stdin) == NULL) { /* EOF ou erro de leitura */
        buf[0] = '\0';
        return 0;
    }
    n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') {
        buf[--n] = '\0';
    } else {
        /* limpa o resto até o \n */
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    if (n > 0 && buf[n - 1] == '\r') 
        buf[n - 1] = '\0';
    return 1;
}

int lerInteiro(const char *msg, int min, int max, int *valor)
{
    char buf[TAM_LINHA];

    for (;;) {
        printf("%s", msg);
        if (!lerLinha(buf, (int)sizeof(buf)))
            return 0;
        if (strToInt(buf, min, max, valor))
            return 1;
        printf("  Valor invalido: escreva um numero inteiro entre %d e %d.\n",
               min, max);
    }
}

int ler_data(const char *msg, char *dest)
{
    char buf[TAM_LINHA];

    for (;;) {
        printf("%s", msg);
        if (!lerLinha(buf, (int)sizeof(buf)))
            return 0;
        if (validarData(buf, dest))
            return 1;
        printf("  Data invalida: use o formato AAAA-MM-DD (ex.: 2023-05-24).\n");
    }
}

int lerDecisao(const char *msg, int *resposta)
{
    char buf[TAM_LINHA];
    size_t i;

    for (;;) {
        printf("%s", msg);
        if (!lerLinha(buf, (int)sizeof(buf)))
            return 0;
        removeTab(buf);
        for (i = 0; buf[i] != '\0'; i++)
            buf[i] = (char)tolower((unsigned char)buf[i]);
        if (strcmp(buf, "s") == 0 || strcmp(buf, "sim") == 0) {
            *resposta = 1;
            return 1;
        }
        if (strcmp(buf, "n") == 0 || strcmp(buf, "nao") == 0) {
            *resposta = 0;
            return 1;
        }
        printf("  Responda com s (sim) ou n (nao).\n");
    }
}