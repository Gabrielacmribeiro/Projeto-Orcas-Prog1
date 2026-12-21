#ifndef OPERATIONS_H
#define OPERATIONS_H

#include "structs.h"

void eventoLimpar(Evento *e);

/* 1 - inserir (A: ficheiro csv, B: teclado); pode aumentar o vetor */
void inserirEvento(Evento **v, int *n);

/* 2 - editar por id (o evento editado passa para o fim) */
void editarEvento(Evento *v, int n);

/* 3 - apagar por id */
void apagarEvento(Evento *v, int *n);

/* 4 - procurar por id ou por data */
void procurarEvento(const Evento *v, int n);

/* 5 - listar por data/hora ou por id (ABB) */
void listarEventos(Evento *v, int n);

/* 1 se n > 0; senao avisa que ainda nao ha eventos e devolve 0 */
int haEventos(int n);

/* Ordena v com uma ABB: porId = 0 usa data/hora, porId != 0 usa o id.
   1 se mudou, 0 se ja estava, -1 sem memoria */
int ordenarEventos(Evento *v, int n, int porId);

/* Tabela de eventos */
void imprimirCabecalho(void);
void imprimirEvento(const Evento *e);

#endif