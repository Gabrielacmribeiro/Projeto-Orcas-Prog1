#ifndef FICHEIRO_H
#define FICHEIRO_H

#include "structs.h"

int ficheiro_existe(char *nome);
int guardar_eventos(char *nome, Evento *v, int n);

#endif