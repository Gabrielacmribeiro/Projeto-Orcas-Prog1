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

// Nomes aceites por coluna (NODC-PT em inglês e orcas.csv em português)
static const char *NOMES_ID[]    = {"id", NULL};
static const char *NOMES_DATA[]  = {"date_time", "data_hora", "datetime", "data", NULL};
static const char *NOMES_LAT[]   = {"latitude", "lat", NULL};
static const char *NOMES_LON[]   = {"longitude", "lon", "lng", NULL};
static const char *NOMES_TIPO[]  = {"type", "tipo", NULL};
static const char *NOMES_PROF[]  = {"depth", "profundidade", NULL};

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

// Devolve o fim do campo a partir de p (separador fora de aspas ou '\0')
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

// Remove BOM UTF-8, aspas e espaços, e passa para minúsculas
static void normalizar_nome(char *s)
{
    char *p = s;
    char *w = s;

    if ((unsigned char)p[0] == 0xEF && (unsigned char)p[1] == 0xBB &&
        (unsigned char)p[2] == 0xBF)
        p += 3;
    for (; *p != '\0'; p++)
        if (*p != '"')
            *w++ = (char)tolower((unsigned char)*p);
    *w = '\0';
    removeTab(s);
}

// Indica se o nome normalizado pertence à lista
static int nome_em(const char *nome, const char *lista[])
{
    int i;

    for (i = 0; lista[i] != NULL; i++)
        if (strcmp(nome, lista[i]) == 0)
            return 1;
    return 0;
}

// Guarda pos em *destino apenas na primeira ocorrência
static void marcar(int *destino, int pos)
{
    if (*destino == -1)
        *destino = pos;
}

int csv_mapear_colunas(char *cabecalho, char sep, MAPA *m)
{
    char campo[TAM_CAMPO];
    char *fim;
    int pos = 0;

    m->pos_id = -1;
    m->pos_data_hora = -1;
    m->pos_latitude = -1;
    m->pos_longitude = -1;
    m->pos_tipo = -1;
    m->pos_profundidade = -1;

<<<<<<< HEAD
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
=======
    fim = strpbrk(cabecalho, "\r\n");
    if (fim != NULL)
        *fim = '\0';

    while (csv_obter_campo(cabecalho, sep, pos, campo, sizeof(campo)) != 1) {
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
>>>>>>> 34647cf1ca7ab27a0d9e315381c4a67a8806ed50
        pos++;
    }

    // Só o id é obrigatório; as restantes colunas em falta ficam vazias
    return (m->pos_id == -1) ? 1 : 0;
}

int csv_obter_campo(const char *linha, char sep, int pos, char *dest, size_t tam)
{
    const char *p = linha, *fim;
    size_t comp;
    int i;

    for (i = 0; i < pos; i++) {
        p = fim_do_campo(p, sep);
        if (*p == '\0')
            return 1;
        p++;
    }
    // Linha vazia não tem campos
    if (pos == 0 && *linha == '\0')
        return 1;

<<<<<<< HEAD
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
=======
    fim = fim_do_campo(p, sep);
    comp = (size_t)(fim - p);
    if (comp >= tam) {
        dest[0] = '\0';
        return 2;
>>>>>>> 34647cf1ca7ab27a0d9e315381c4a67a8806ed50
    }
    memcpy(dest, p, comp);
    dest[comp] = '\0';
    removeTab(dest);
    // Remove aspas exteriores se o campo vier citado
    comp = strlen(dest);
    if (comp >= 2 && dest[0] == '"' && dest[comp - 1] == '"') {
        memmove(dest, dest + 1, comp - 2);
        dest[comp - 2] = '\0';
        removeTab(dest);
    }
    return 0;
}

// Verifica valores vazios ou nulos comuns no CSV
static int campo_vazio(const char *s)
{
    return s[0] == '\0' || strcmp(s, "NA") == 0 || strcmp(s, "na") == 0 ||
           strcmp(s, "N/A") == 0 || strcmp(s, "null") == 0 ||
           strcmp(s, "NULL") == 0 || strcmp(s, "NaN") == 0 ||
           strcmp(s, "nan") == 0;
}

// Lê o campo pos (ou deixa vazio se não existir); 1 se exceder o buffer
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

    fim = strpbrk(linha, "\r\n");
    if (fim != NULL)
        *fim = '\0';

    e->id = 0;
    e->data_hora[0] = '\0';
    e->latitude = SEM_VALOR_REAL;
    e->longitude = SEM_VALOR_REAL;
    e->tipo[0] = '\0';
    e->profundidade = SEM_VALOR_REAL;

    // id obrigatório e inteiro positivo
    if (ler_campo(linha, sep, m->pos_id, texto) != 0 ||
        !strToInt(texto, 1, INT_MAX, &e->id))
        return 1;

    // Data/hora opcional, mas validada se presente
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

    // Tipo normalizado por validarTipo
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

// Lê uma linha completa; descarta o resto e devolve 2 se ultrapassar o buffer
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

// Indica se a linha só tem espaços ou quebras de linha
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
    char linha[TAM_LINHA_CSV], separador;
    int capacidade = 100, estado;
    FILE *f;

<<<<<<< HEAD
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
=======
    *v = NULL;
    *n = 0;
    if (lidas != NULL)
        *lidas = 0;

    f = fopen(nome, "r");
    if (f == NULL)
        return CSV_ERRO_ABRIR;

    // Ignora linhas vazias antes do cabeçalho
    do {
        estado = ler_linha_csv(f, linha, (int)sizeof(linha));
    } while (estado == 1 && linha_em_branco(linha));
    if (estado == 0) {
        fclose(f);
        return CSV_ERRO_ABRIR;
    }

    separador = csv_encontrar_separador(linha);
    if (estado == 2 || csv_mapear_colunas(linha, separador, &mapa) != 0) {
        fclose(f);
        return CSV_SEM_ID;
>>>>>>> 34647cf1ca7ab27a0d9e315381c4a67a8806ed50
    }

    *v = (Evento *)malloc((size_t)capacidade * sizeof(Evento));
    if (*v == NULL) {
        fclose(f);
<<<<<<< HEAD
        return 3;                        /* 3 = sem memoria */
=======
        return CSV_SEM_MEMORIA;
>>>>>>> 34647cf1ca7ab27a0d9e315381c4a67a8806ed50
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
<<<<<<< HEAD
                return 3;
=======
                *n = 0;
                return CSV_SEM_MEMORIA;
>>>>>>> 34647cf1ca7ab27a0d9e315381c4a67a8806ed50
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

<<<<<<< HEAD
int carregar_eventos_info(const char *nome, Evento **v, int *n, int *lidas)
=======
int carregar_eventos(const char *nome, Evento **v, int *n)
>>>>>>> 34647cf1ca7ab27a0d9e315381c4a67a8806ed50
{
    return carregar_eventos_info(nome, v, n, NULL);
}