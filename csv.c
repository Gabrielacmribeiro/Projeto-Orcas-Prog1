#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "csv.h"

char csv_encontrar_separador(char *s)
{
    int cont1 = 0, cont2 = 0;

    while (*s != '\0') {
        if (*s == ';')
            cont1++;
        if (*s == ',')
            cont2++;
        s++;
    }

    if (cont2 > cont1)
        return ',';
    else
        return ';';
}

int csv_mapear_colunas(char *cabecalho, char sep, MAPA *m)
{
    int pos = 0, comp, verif = 0;
    char *inicio = cabecalho, *fim;

    m->pos_id = -1;
    m->pos_data_hora = -1;
    m->pos_latitude = -1;
    m->pos_longitude = -1;
    m->pos_tipo = -1;
    m->pos_profundidade = -1;

    /* saltar o BOM UTF-8: o CSV original comeca com EF BB BF antes de FID */
    if (strlen(inicio) >= 3
            && (unsigned char)inicio[0] == 0xEF
            && (unsigned char)inicio[1] == 0xBB
            && (unsigned char)inicio[2] == 0xBF)
        inicio += 3;

    fim = strchr(inicio, '\r');
    if (fim != NULL)
        *fim = '\0';
    fim = strchr(inicio, '\n');
    if (fim != NULL)
        *fim = '\0';

    while (inicio != NULL) {
        fim = strchr(inicio, sep);
        if (fim != NULL)
            comp = (int)(fim - inicio);
        else
            comp = (int)strlen(inicio);

        /* aceita os nomes do CSV original (ingles) e os do orcas.csv (portugues) */
        if (comp == 2 && strncmp(inicio, "id", comp) == 0)
            m->pos_id = pos;
        else if (comp == 9 && (strncmp(inicio, "date_time", comp) == 0
                    || strncmp(inicio, "data_hora", comp) == 0))
            m->pos_data_hora = pos;
        else if (comp == 8 && strncmp(inicio, "latitude", comp) == 0)
            m->pos_latitude = pos;
        else if (comp == 9 && strncmp(inicio, "longitude", comp) == 0)
            m->pos_longitude = pos;
        else if (comp == 4 && (strncmp(inicio, "type", comp) == 0
                    || strncmp(inicio, "tipo", comp) == 0))
            m->pos_tipo = pos;
        else if ((comp == 5 && strncmp(inicio, "depth", comp) == 0)
                || (comp == 12 && strncmp(inicio, "profundidade", comp) == 0))
            m->pos_profundidade = pos;

        if (fim != NULL)
            inicio = fim + 1;
        else
            inicio = NULL;
        pos++;
    }

    if (m->pos_id == -1) {
        printf("A coluna id nao foi encontrada !\n");
        verif++;
    }
    if (m->pos_data_hora == -1) {
        printf("A coluna data_hora nao foi encontrada !\n");
        verif++;
    }
    if (m->pos_latitude == -1) {
        printf("A coluna latitude nao foi encontrada !\n");
        verif++;
    }
    if (m->pos_longitude == -1) {
        printf("A coluna longitude nao foi encontrada !\n");
        verif++;
    }
    if (m->pos_tipo == -1) {
        printf("A coluna tipo nao foi encontrada !\n");
        verif++;
    }
    if (m->pos_profundidade == -1) {
        printf("A coluna profundidade nao foi encontrada !\n");
        verif++;
    }

    return (verif != 0) ? 1 : 0;
}

int csv_obter_campo(char linha[], char sep, int pos, char *dest)
{
    char *p = linha, *fim;
    int comp, i;

    for (i = 0; i < pos; i++) {
        p = strchr(p, sep);
        if (p == NULL)
            return 1;
        p++;
    }

    fim = strchr(p, sep);
    if (fim != NULL)
        comp = (int)(fim - p);
    else
        comp = (int)strlen(p);

    strncpy(dest, p, (size_t)comp);
    dest[comp] = '\0';

    return 0;
}

int csv_parse_evento(char linha[], char sep, MAPA *m, Evento *e)
{
    char *fim, texto[64];
    int cmpvalido = 0;

    fim = strchr(linha, '\r');
    if (fim != NULL)
        *fim = '\0';
    fim = strchr(linha, '\n');
    if (fim != NULL)
        *fim = '\0';

    cmpvalido = csv_obter_campo(linha, sep, m->pos_id, texto);
    if (cmpvalido == 0)
        e->id = atoi(texto);
    else
        return 1;

    cmpvalido = csv_obter_campo(linha, sep, m->pos_data_hora, texto);
    if (cmpvalido == 0) {
        if (strlen(texto) >= TAM_DATA_HORA)
            texto[TAM_DATA_HORA - 1] = '\0';
        strcpy(e->data_hora, texto);
    } else {
        return 1;
    }

    cmpvalido = csv_obter_campo(linha, sep, m->pos_latitude, texto);
    if (cmpvalido == 0)
        e->latitude = atof(texto);
    else
        return 1;

    cmpvalido = csv_obter_campo(linha, sep, m->pos_longitude, texto);
    if (cmpvalido == 0)
        e->longitude = atof(texto);
    else
        return 1;

    cmpvalido = csv_obter_campo(linha, sep, m->pos_tipo, texto);
    if (cmpvalido == 0) {
        /* o original traz "InteraÃ§Ã£o" (mojibake): normalizar para o valor canonico */
        if (strncmp(texto, "Intera", 6) == 0)
            strcpy(e->tipo, TIPO_INTERACAO);
        else if (strncmp(texto, "Avist", 5) == 0)
            strcpy(e->tipo, TIPO_AVISTAMENTO);
        else {
            if (strlen(texto) >= TAM_TIPO)
                texto[TAM_TIPO - 1] = '\0';
            strcpy(e->tipo, texto);
        }
    } else {
        return 1;
    }

    cmpvalido = csv_obter_campo(linha, sep, m->pos_profundidade, texto);
    if (cmpvalido == 0) {
        if (texto[0] == 'n' || texto[0] == 'N' || texto[0] == '\0')
            e->profundidade = SEM_VALOR_REAL;
        else
            e->profundidade = atof(texto);
    } else {
        return 1;
    }

    return 0;
}

int carregar_eventos(char *nome, Evento **v, int *n)
{
    Evento temporario, *tmp;
    MAPA mapa;
    char cabecalho[520], separador, linha[520];
    int confirmacao_menu = 0, capacidade = 100;
    FILE *f = fopen(nome, "r");

    if (f == NULL)
        return 1;                        /* 1 = nao abriu */

    if (fgets(cabecalho, sizeof(cabecalho), f) == NULL) {
        fclose(f);
        return 1;                        /* ficheiro vazio */
    }

    separador = csv_encontrar_separador(cabecalho);
    confirmacao_menu = csv_mapear_colunas(cabecalho, separador, &mapa);
    if (confirmacao_menu != 0) {
        fclose(f);
        return 2;                        /* 2 = falta uma coluna */
    }

    *v = (Evento *)malloc((size_t)capacidade * sizeof(Evento));
    if (*v == NULL) {
        fclose(f);
        return 3;                        /* 3 = sem memoria */
    }
    *n = 0;

    while (fgets(linha, sizeof(linha), f) != NULL) {
        if (csv_parse_evento(linha, separador, &mapa, &temporario) != 0)
            continue;

        if (*n == capacidade) {
            tmp = (Evento *)realloc(*v, (size_t)(capacidade * 2) * sizeof(Evento));
            if (tmp == NULL) {
                fclose(f);
                free(*v);
                *v = NULL;
                return 3;
            }
            *v = tmp;
            capacidade *= 2;
        }

        (*v)[*n] = temporario;
        (*n)++;
    }

    fclose(f);
    return 0;
}

int carregar_eventos_info(const char *nome, Evento **v, int *n, int *lidas)
{
    int rc = carregar_eventos((char *)nome, v, n);

    if (lidas != NULL)
        *lidas = (rc == 0) ? *n : 0;

    return rc;
}