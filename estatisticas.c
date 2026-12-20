#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "csv.h"
#include "structs.h"
#include "entradas.h"
#include "operations.h"
#include "estatisticas.h"
#include "ficheiro.h"

#ifndef SEM_VALOR_REAL
#define SEM_VALOR_REAL (-1.0)
#endif

#define ANO_BASE ANO_MIN                 
#define N_ANOS (ANO_MAX - ANO_MIN + 1)  

/* Guarda todos os valores calculados para o relatorio */
typedef struct {
    int total;
    int avistamentos;
    int interacoes;
    int por_ano[N_ANOS];
    int n_prof;             /* eventos que tem profundidade */
    double soma_prof;
    double min_prof;
    double max_prof;
    char mais_recente[20];  /* data/hora do evento mais recente */
} Stats;

/* Percorre o vetor de eventos (por ponteiro) e preenche as estatisticas */
static void calcular_stats(const Evento *v, int n, Stats *s)
{
    int i, ano;
    char buf[5];
    const Evento *e;

    memset(s, 0, sizeof(Stats));

    for (i = 0; i < n; i++) {
        e = v + i;
        s->total++;

        /* tipo: "Intera" evita problemas com o acento (UTF-8) */
        if (strcmp(e->tipo, "Avistamento") == 0)
            s->avistamentos++;
        else if (strncmp(e->tipo, "Intera", 6) == 0)
            s->interacoes++;

        /* ano = 4 primeiros caracteres da data (AAAA-MM-DDThh:mm:ss) */
        if (strlen(e->data_hora) >= 4) {
            strncpy(buf, e->data_hora, 4);
            buf[4] = '\0';
            ano = atoi(buf) - ANO_BASE;
            if (ano >= 0 && ano < N_ANOS)
                s->por_ano[ano]++;

            /* formato ISO: comparar texto equivale a comparar datas */
            if (strcmp(e->data_hora, s->mais_recente) > 0) {
                strncpy(s->mais_recente, e->data_hora, 19);
                s->mais_recente[19] = '\0';
            }
        }

        /* eventos sem profundidade (SEM_VALOR_REAL) sao ignorados */
        if (e->profundidade != SEM_VALOR_REAL) {
            if (s->n_prof == 0 || e->profundidade < s->min_prof)
                s->min_prof = e->profundidade;
            if (s->n_prof == 0 || e->profundidade > s->max_prof)
                s->max_prof = e->profundidade;
            s->soma_prof += e->profundidade;
            s->n_prof++;
        }
    }
}

/* Escreve o relatorio em qualquer FILE* (ecra ou ficheiro): evita repetir codigo */
static void imprimir_relatorio(FILE *out, const Stats *s)
{
    int i;

    fprintf(out, "===== Relatorio de Eventos com Orcas =====\n");
    fprintf(out, "Total de eventos: %d\n", s->total);
    fprintf(out, "Avistamentos: %d (%.1f%%)\n", s->avistamentos,
            s->total > 0 ? 100.0 * s->avistamentos / s->total : 0.0);
    fprintf(out, "Interacoes: %d (%.1f%%)\n", s->interacoes,
            s->total > 0 ? 100.0 * s->interacoes / s->total : 0.0);

    fprintf(out, "Eventos por ano:\n");
    for (i = 0; i < N_ANOS; i++) {
        if (s->por_ano[i] > 0)
            fprintf(out, "  %d: %d\n", ANO_BASE + i, s->por_ano[i]);
    }

    if (s->n_prof > 0)
        fprintf(out, "Profundidade (m): media %.1f | minima %.1f | maxima %.1f\n",
                s->soma_prof / s->n_prof, s->min_prof, s->max_prof);
    else
        fprintf(out, "Profundidade (m): sem dados\n");

    if (s->mais_recente[0] != '\0')
        fprintf(out, "Evento mais recente: %s\n", s->mais_recente);
    else
        fprintf(out, "Evento mais recente: sem dados\n");
}

void estatisticas(void)
{
    Evento *v = NULL;
    int n = 0;
    Stats s;
    FILE *rel;

    /* carrega orcas.csv para memoria (usa as funcoes do csv.c) */
    if (carregar_eventos(FICHEIRO_EVENTOS, &v, &n) != 0) {
        printf("Nao foi possivel ler %s.\n", FICHEIRO_EVENTOS);
        return;
    }

    /* enunciado: sem eventos registados esta opcao nao pode ser executada */
    if (!haEventos(n)) {
        printf("Nao existem eventos registados.\n");
        free(v);
        return;
    }

    calcular_stats(v, n, &s);
    free(v);

    imprimir_relatorio(stdout, &s);

    rel = fopen("relatorio_orcas.txt", "w");
    if (rel == NULL) {
        printf("Erro ao criar relatorio_orcas.txt\n");
        return;
    }
    imprimir_relatorio(rel, &s);
    if (fclose(rel) != 0)
        printf("Erro ao gravar relatorio_orcas.txt\n");
    else
        printf("Relatorio gravado em relatorio_orcas.txt\n");
}