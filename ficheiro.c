#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ficheiro.h"


void eventoLimpar(Evento *e)
{
    e->id = 0;
    e->data_hora[0] = '\0';
    e->latitude = SEM_VALOR_REAL;
    e->longitude = SEM_VALOR_REAL;
    e->tipo[0] = '\0';
    e->profundidade = SEM_VALOR_REAL;
}


int ficheiro_existe(char *nome){
    FILE *f = fopen(nome, "r");

    if(f == NULL){
        return 1;
    } else{
        fclose(f);
        return 0;
    }
}


int guardar_eventos(const char *nome, const Evento *v, int n)
{
    FILE *f = fopen(nome, "w");
    int i;

    if (f == NULL) {
        return 1;
    }

    fprintf(f, "%s\n", CABECALHO_CSV);

    for (i = 0; i < n; i++) {
        fprintf(f, "%d;%s;%.6f;%.6f;%s;%.6f\n",
                v[i].id,
                v[i].data_hora,
                v[i].latitude,
                v[i].longitude,
                v[i].tipo,
                v[i].profundidade);
    }

    fclose(f);
    return 0;
}

int guardar_eventos_seguro(const Evento *v, int n)
{
    if (guardar_eventos(FICHEIRO_TEMP, v, n) != 0) {
        remove(FICHEIRO_TEMP);               /* orcas.csv nao foi tocado */
        return 1;
    }
    if (rename(FICHEIRO_TEMP, FICHEIRO_EVENTOS) == 0)
        return 0;
    /* No Windows o rename falha se o destino existir: remove-se primeiro.
       Se algo falhar a meio, orcas.tmp fica com os dados completos. */
    if (remove(FICHEIRO_EVENTOS) != 0)
        return 1;
    if (rename(FICHEIRO_TEMP, FICHEIRO_EVENTOS) != 0)
        return 1;
    return 0;
}

void ficheiro_recuperar(void)
{
    if (ficheiro_existe(FICHEIRO_EVENTOS) != 0 && ficheiro_existe(FICHEIRO_TEMP) == 0)
        rename(FICHEIRO_TEMP, FICHEIRO_EVENTOS);
}
