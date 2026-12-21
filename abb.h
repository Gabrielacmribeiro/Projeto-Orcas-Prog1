#ifndef ABB_H
#define ABB_H

#include "structs.h"

/* Nó da árvore de busca: guarda um evento e liga aos filhos  */
/* Usa compararEventos() de filtros.c: primeiro data/hora e, em empate, o id */
typedef struct NoABB {
    Evento evento;
    struct NoABB *esq;
    struct NoABB *dir;
} NoABB;

/* Comparador de dois eventos: <0, 0 ou >0, como o strcmp */
typedef int (*CmpEvento)(const Evento *, const Evento *);

/* Insere uma cópia do evento na árvore (iguais vão para a direita); 1 = ok, 0 = sem memória */
int abbInserir(NoABB **raiz, const Evento *e);

/* Igual, mas ordena pelo comparador recebido (ex.: compararEventosPorId) */
int abbInserirCmp(NoABB **raiz, const Evento *e, CmpEvento cmp);

/* Percorre em-ordem e copia do mais antigo ao mais recente para v a partir de *pos */
void abbEmOrdem(const NoABB *raiz, Evento *v, int *pos);

/* Conta os nós e calcula a altura da árvore (0 se estiver vazia) */
int abbContar(const NoABB *raiz);
int abbAltura(const NoABB *raiz);

/* Apaga todos os nós em pós-ordem e deixa *raiz a NULL */
void abbLibertar(NoABB **raiz);

/* Baralha o vetor (Fisher-Yates) antes de inserir para evitar árvore degenerada em lista */
void abbBaralhar(Evento *v, int n);

#endif