#include <stdio.h>
#include <stdlib.h>
#include "filtros.h"
#include "abb.h"

int abbInserirCmp(NoABB **raiz, const Evento *e, CmpEvento cmp)
{
    NoABB **p = raiz; /* Guarda o endereço do ponteiro que vai receber o novo nó */
    NoABB *novo = (NoABB *)malloc(sizeof(NoABB));

    if (novo == NULL)
        return 0;
    novo->evento = *e;
    novo->esq = NULL;
    novo->dir = NULL;

    /* Desce na árvore até achar um encaixe livre: esquerda se vier antes */
    while (*p != NULL) {
        if (cmp(e, &(*p)->evento) < 0)
            p = &(*p)->esq;
        else
            p = &(*p)->dir;
    }
    *p = novo;
    return 1;
}

int abbInserir(NoABB **raiz, const Evento *e)
{
    return abbInserirCmp(raiz, e, compararEventos); /* ordem cronológica */
}

void abbEmOrdem(const NoABB *raiz, Evento *v, int *pos)
{
    if (raiz == NULL)
        return;
    abbEmOrdem(raiz->esq, v, pos); /* Primeiro os que vêm antes */
    v[*pos] = raiz->evento; /* Depois o evento deste nó */
    (*pos)++;
    abbEmOrdem(raiz->dir, v, pos); /* Por fim os que vêm depois */
}

int abbContar(const NoABB *raiz)
{
    if (raiz == NULL)
        return 0;
    return 1 + abbContar(raiz->esq) + abbContar(raiz->dir);
}

int abbAltura(const NoABB *raiz)
{
    int e, d;

    if (raiz == NULL)
        return 0;
    e = abbAltura(raiz->esq);
    d = abbAltura(raiz->dir);
    return 1 + (e > d ? e : d);
}

void abbLibertar(NoABB **raiz)
{
    if (*raiz == NULL)
        return;
    abbLibertar(&(*raiz)->esq);
    abbLibertar(&(*raiz)->dir);
    free(*raiz);
    *raiz = NULL;
}

void abbBaralhar(Evento *v, int n)
{
    static unsigned long estado = 2463534242UL; /* Semente fixa para repetir o mesmo baralhamento */
    int i, j;
    Evento tmp;

    for (i = n - 1; i > 0; i--) {
        estado = estado * 1103515245UL + 12345UL; /* Conta simples para gerar o proximo numero */
        j = (int)((estado >> 8) % (unsigned long)(i + 1));
        tmp = v[i];
        v[i] = v[j];
        v[j] = tmp;
    }
}