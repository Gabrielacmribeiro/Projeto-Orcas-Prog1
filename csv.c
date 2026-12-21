#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>

#include "csv.h"
#include "entradas.h"
#include "filtros.h"

#define TAM_LINHA_CSV 1024
#define TAM_CAMPO     128

/* Nomes aceites por coluna: NODC-PT em ingles e orcas.csv em portugues. */
static const char *NOMES_ID[]   = {"id", NULL};
static const char *NOMES_DATA[] = {"date_time", "data_hora", "datetime", "data", NULL};
static const char *NOMES_LAT[]  = {"latitude", "lat", NULL};
static const char *NOMES_LON[]  = {"longitude", "lon", "lng", NULL};
static const char *NOMES_TIPO[] = {"type", "tipo", NULL};
static const char *NOMES_PROF[] = {"depth", "profundidade", NULL};

char csv_encontrar_separador(const char *s)
{
    static const char candidatos[] = ";,\t|";
    int cont[4] = {0, 0, 0, 0};
    int i, melhor = 0;

    for (; *s != '\0'; s++)
        for (i = 0; i < 4; i++)
            if (*s == candidatos[i])
                cont[i]++;
    for (i = 1; i < 4; i++)
        if (cont[i] > cont[melhor])
            melhor = i;
    return candidatos[melhor];
}

/* Fim do campo a partir de p: separador fora de aspas ou '\0'. */
static const char *fim_do_campo(const char *p, char sep)
{
    int aspas = 0;

    for (; *p != '\0'; p++) {
        if (*p == '"')
            aspas = !aspas;
        else if (*p == sep && !aspas)
            return p;
    }
    return p;
}

/* Remove BOM UTF-8, aspas e espacos, e passa para minusculas. */
static void normalizar_nome(char *s)
{
    char *p = s;
    char *w = s;

    if ((unsigned char)p[0] == 0xEF && (unsigned char)p[1] == 0xBB
            && (unsigned char)p[2] == 0xBF)
        p += 3;
    for (; *p != '\0'; p++)
        if (*p != '"')
            *w++ = (char)tolower((unsigned char)*p);
    *w = '\0';
    removeTab(s);
}

/* Indica se o nome normalizado pertence a lista. */
static int nome_em(const char *nome, const char *lista[])
{
    int i;

    for (i = 0; lista[i] != NULL; i++)
        if (strcmp(nome, lista[i]) == 0)
            return 1;
    return 0;
}

/* Guarda pos em *destino apenas na primeira ocorrencia. */
static void marcar(int *destino, int pos)
{
    if (*destino == -1)
        *destino = pos;
}

int csv_mapear_colunas(const char *cabecalho, char sep, MAPA *m)
{
    char campo[TAM_CAMPO];
    const char *p = cabecalho, *fim;
    size_t comp;
    int pos = 0;

    if (m == NULL || cabecalho == NULL)
        return 1;

    m->pos_id = -1;
    m->pos_data_hora = -1;
    m->pos_latitude = -1;
    m->pos_longitude = -1;
    m->pos_tipo = -1;
    m->pos_profundidade = -1;

    while (*p != '\0') {
        fim = fim_do_campo(p, sep);
        comp = (size_t)(fim - p);
        if (comp >= sizeof(campo))
            comp = sizeof(campo) - 1;
        memcpy(campo, p, comp);
        campo[comp] = '\0';
        normalizar_nome(campo);

        if (nome_em(campo, NOMES_ID))
            marcar(&m->pos_id, pos);
        else if (nome_em(campo, NOMES_DATA))
            marcar(&m->pos_data_hora, pos);
        else if (nome_em(campo, NOMES_LAT))
            marcar(&m->pos_latitude, pos);
        else if (nome_em(campo, NOMES_LON))
            marcar(&m->pos_longitude, pos);
        else if (nome_em(campo, NOMES_TIPO))
            marcar(&m->pos_tipo, pos);
        else if (nome_em(campo, NOMES_PROF))
            marcar(&m->pos_profundidade, pos);

        if (*fim == '\0')
            break;
        p = fim + 1;
        pos++;
    }

    /* So o id e obrigatorio; as restantes colunas em falta ficam vazias. */
    return (m->pos_id == -1) ? 1 : 0;
}

int csv_obter_campo(const char *linha, char sep, int pos, char *dest, size_t tam)
{
    const char *p = linha, *fim;
    size_t comp;
    int i, truncado = 0;

    if (dest == NULL || tam == 0 || linha == NULL || pos < 0)
        return 1;
    dest[0] = '\0';

    /* Linha vazia nao tem campos. */
    if (pos == 0 && *linha == '\0')
        return 1;

    for (i = 0; i < pos; i++) {
        p = fim_do_campo(p, sep);
        if (*p == '\0')
            return 1;
        p++;
    }

    fim = fim_do_campo(p, sep);
    comp = (size_t)(fim - p);
    if (comp >= tam) {
        comp = tam - 1;
        truncado = 1;
    }
    memcpy(dest, p, comp);
    dest[comp] = '\0';
    removeTab(dest);

    /* Remove aspas exteriores se o campo vier citado. */
    comp = strlen(dest);
    if (comp >= 2 && dest[0] == '"' && dest[comp - 1] == '"') {
        memmove(dest, dest + 1, comp - 2);
        dest[comp - 2] = '\0';
        removeTab(dest);
    }
    return truncado ? 2 : 0;
}

/* Verifica valores vazios ou nulos comuns no CSV. */
static int campo_vazio(const char *s)
{
    return s[0] == '\0' || strcmp(s, "NA") == 0 || strcmp(s, "na") == 0
           || strcmp(s, "N/A") == 0 || strcmp(s, "null") == 0
           || strcmp(s, "NULL") == 0 || strcmp(s, "NaN") == 0
           || strcmp(s, "nan") == 0;
}

/* Le o campo pos (ou deixa vazio se nao existir); 1 se exceder o buffer. */
static int ler_campo(const char *linha, char sep, int pos, char *texto)
{
    texto[0] = '\0';
    if (pos < 0)
        return 0;
    if (csv_obter_campo(linha, sep, pos, texto, TAM_CAMPO) == 2)
        return 1;
    if (campo_vazio(texto))
        texto[0] = '\0';
    return 0;
}

int csv_parse_evento(char linha[], char sep, const MAPA *m, Evento *e)
{
    char texto[TAM_CAMPO];
    char *fim;

    if (linha == NULL || m == NULL || e == NULL)
        return 1;

    fim = strpbrk(linha, "\r\n");
    if (fim != NULL)
        *fim = '\0';

    e->id = 0;
    e->data_hora[0] = '\0';
    e->latitude = SEM_VALOR_REAL;
    e->longitude = SEM_VALOR_REAL;
    e->tipo[0] = '\0';
    e->profundidade = SEM_VALOR_REAL;

    /* id obrigatorio e inteiro positivo */
    if (ler_campo(linha, sep, m->pos_id, texto) != 0
            || !strToInt(texto, 1, INT_MAX, &e->id))
        return 1;

    /* Data/hora opcional, mas validada se presente */
    if (ler_campo(linha, sep, m->pos_data_hora, texto) != 0)
        return 1;
    if (texto[0] != '\0' && !validarDataHora(texto, e->data_hora))
        return 1;

    if (ler_campo(linha, sep, m->pos_latitude, texto) != 0)
        return 1;
    if (texto[0] != '\0' && !strToReal(texto, LAT_MIN, LAT_MAX, &e->latitude))
        return 1;

    if (ler_campo(linha, sep, m->pos_longitude, texto) != 0)
        return 1;
    if (texto[0] != '\0' && !strToReal(texto, LON_MIN, LON_MAX, &e->longitude))
        return 1;

    /* Tipo normalizado por validarTipo (trata tambem o mojibake do original) */
    if (ler_campo(linha, sep, m->pos_tipo, texto) != 0)
        return 1;
    if (texto[0] != '\0' && !validarTipo(texto, e->tipo))
        return 1;

    if (ler_campo(linha, sep, m->pos_profundidade, texto) != 0)
        return 1;
    if (texto[0] != '\0' && !strToReal(texto, PROF_MIN, PROF_MAX, &e->profundidade))
        return 1;

    return 0;
}

/* Le uma linha completa; descarta o resto e devolve 2 se ultrapassar o buffer. */
static int ler_linha_csv(FILE *f, char *linha, int tam)
{
    int c;
    size_t len;

    if (fgets(linha, tam, f) == NULL)
        return 0;
    len = strlen(linha);
    if (len > 0 && linha[len - 1] != '\n' && !feof(f)) {
        while ((c = fgetc(f)) != EOF && c != '\n')
            ;
        return 2;
    }
    return 1;
}

/* Indica se a linha so tem espacos ou quebras de linha. */
static int linha_em_branco(const char *s)
{
    for (; *s != '\0'; s++)
        if (!isspace((unsigned char)*s))
            return 0;
    return 1;
}

int carregar_eventos_info(const char *nome, Evento **v, int *n, int *lidas)
{
    Evento temporario, *tmp;
    MAPA mapa;
    char cabecalho[TAM_LINHA_CSV], linha[TAM_LINHA_CSV], separador;
    int capacidade = 100, estado, confirmacao;
    FILE *f;

    if (nome == NULL || v == NULL || n == NULL)
        return CSV_ERRO_ABRIR;

    *v = NULL;
    *n = 0;
    if (lidas != NULL)
        *lidas = 0;

    f = fopen(nome, "r");
    if (f == NULL)
        return CSV_ERRO_ABRIR;           /* 1 = nao abriu */

    if (fgets(cabecalho, sizeof(cabecalho), f) == NULL) {
        fclose(f);
        return CSV_ERRO_ABRIR;           /* ficheiro vazio */
    }

    separador = csv_encontrar_separador(cabecalho);
    confirmacao = csv_mapear_colunas(cabecalho, separador, &mapa);
    if (confirmacao != 0) {
        fclose(f);
        return CSV_ERRO_COLUNA;          /* 2 = falta a coluna id */
    }

    *v = (Evento *)malloc((size_t)capacidade * sizeof(Evento));
    if (*v == NULL) {
        fclose(f);
        return CSV_ERRO_MEMORIA;         /* 3 = sem memoria */
    }

    while ((estado = ler_linha_csv(f, linha, (int)sizeof(linha))) != 0) {
        if (estado == 1 && linha_em_branco(linha))
            continue;
        if (lidas != NULL)
            (*lidas)++;
        if (estado == 2 || csv_parse_evento(linha, separador, &mapa, &temporario) != 0)
            continue;

        if (*n == capacidade) {
            tmp = (Evento *)realloc(*v, (size_t)(capacidade * 2) * sizeof(Evento));
            if (tmp == NULL) {
                fclose(f);
                free(*v);
                *v = NULL;
                *n = 0;
                return CSV_ERRO_MEMORIA;
            }
            *v = tmp;
            capacidade *= 2;
        }
        (*v)[*n] = temporario;
        (*n)++;
    }

    fclose(f);
    return CSV_OK;
}

int carregar_eventos(char *nome, Evento **v, int *n)
{
    return carregar_eventos_info(nome, v, n, NULL);
}