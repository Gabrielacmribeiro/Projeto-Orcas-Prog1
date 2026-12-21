#ifndef FICHEIRO_H
#define FICHEIRO_H

#include "structs.h"

#define FICHEIRO_EVENTOS "orcas.csv"
#define FICHEIRO_TEMP    "orcas.tmp"
#define FICHEIRO_ORIGEM  "orcas_original.csv"
#define FICHEIRO_BACKUP  "orcas.bak"
#define CABECALHO_CSV    "id;data_hora;latitude;longitude;tipo;profundidade"

int ficheiro_existe(char *nome);
int guardar_eventos(const char *nome, const Evento *v, int n);
int guardar_eventos_seguro(const Evento *v, int n);
/* Recupera orcas.tmp para orcas.csv  */
void ficheiro_recuperar(void);

#endif