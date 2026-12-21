#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "entradas.h"
#include "filtros.h"

#define TAM_BUF 64   


int strToReal(const char *s, double min, double max, double *valor)
{
    char buf[TAM_BUF];
    char *fim;
    double v;
    size_t i;

    if (valor == NULL || !copiarAparado(s, buf, sizeof(buf)))
        return 0;
    if (buf[0] == '\0')
        return 0;
    /* So aceita numeros e sinais */
    if (strspn(buf, "0123456789+-.,eE") != strlen(buf))
        return 0;
    for (i = 0; buf[i] != '\0'; i++)        /* troca a virgula pot um ponto */
        if (buf[i] == ',')
            buf[i] = '.';
    errno = 0;
    v = strtod(buf, &fim);
    if (errno == ERANGE || fim == buf || *fim != '\0')
        return 0;
    if (!(v >= min && v <= max))              
        return 0;
    *valor = v;
    return 1;
}

int validarDataHora(const char *s, char *saida)
{
    char buf[TAM_BUF];
    char data[11], dataOk[11];
    const char *resto;
    int hora, min, seg;

    if (saida == NULL || !copiarAparado(s, buf, sizeof(buf)))
        return 0;
    if (strlen(buf) < 16)                    
        return 0;

    /* AAAA-MM-DD */
    memcpy(data, buf, 10);
    data[10] = '\0';
    if (!validarData(data, dataOk))
        return 0;

    /* Serapara a hora da data */
    if (buf[10] != 'T' && buf[10] != 't' && buf[10] != ' ')
        return 0;

    /* hh:mm */
    if (!soDigitos(buf + 11, 2) || buf[13] != ':' || !soDigitos(buf + 14, 2))
        return 0;
    hora = digitosParaInt(buf + 11, 2);
    min  = digitosParaInt(buf + 14, 2);
    if (hora > 23 || min > 59)
        return 0;

    /* default 0 caso nao haja segundos */
    seg = 0;
    resto = buf + 16;
    if (*resto == ':') {
        if (!soDigitos(resto + 1, 2))
            return 0;
        seg = digitosParaInt(resto + 1, 2);
        if (seg > 59)
            return 0;
        resto += 3;
    }
    if (*resto == '.') {
        resto++;
        if (!isdigit((unsigned char)*resto))
            return 0;
        while (isdigit((unsigned char)*resto))
            resto++;
    }
    if (*resto == 'Z' || *resto == 'z')
        resto++;
    if (*resto != '\0')                    /* sobrou lixo */
        return 0;

    sprintf(saida, "%sT%02d:%02d:%02d", dataOk, hora, min, seg);
    return 1;
}

/* Aceitar tipos de dados em diferentes formas */
static const struct {
    const char *variante;
    const char *canonico;
} TABELA_TIPOS[] = {
    {"avistamento",                    TIPO_AVISTAMENTO},
    {"interacao",                    TIPO_INTERACAO},   /* sem acentos   */
    {"intera\303\247\303\243o",                 TIPO_INTERACAO},   /* UTF-8         */
    {"intera\347\343o",                    TIPO_INTERACAO},   /* Latin-1/1252  */
    {"intera\207\306o",                    TIPO_INTERACAO},   /* CP850 (cmd)   */
    {"intera\303\203\302\247\303\203\302\243o", TIPO_INTERACAO}    /* UTF-8 e Latin-1  */
};

int validarTipo(const char *s, char *saida)
{
    char buf[TAM_BUF];
    size_t i;

    if (saida == NULL || !copiarAparado(s, buf, sizeof(buf)))
        return 0;
    for (i = 0; buf[i] != '\0'; i++)         
        buf[i] = (char)tolower((unsigned char)buf[i]);
    for (i = 0; i < sizeof(TABELA_TIPOS) / sizeof(TABELA_TIPOS[0]); i++) {
        if (strcmp(buf, TABELA_TIPOS[i].variante) == 0) {
            strcpy(saida, TABELA_TIPOS[i].canonico);
            return 1;
        }
    }
    return 0;
}

int eventoTemId(const Evento *e, int id)
{
    return e->id == id;
}

int eventoNaData(const Evento *e, const char *data)
{
    return strlen(e->data_hora) >= 10 && strncmp(e->data_hora, data, 10) == 0;
}

int compararEventos(const Evento *a, const Evento *b)
{
    int c = strcmp(a->data_hora, b->data_hora);

    if (c != 0)
        return c;
    return (a->id > b->id) - (a->id < b->id);
}

int compararEventosPorId(const Evento *a, const Evento *b)
{
    return (a->id > b->id) - (a->id < b->id);
}