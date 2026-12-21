#ifndef FILTROS_H
#define FILTROS_H

#include "structs.h"



/* Passa de string pra double */
int strToReal(const char *s, double min, double max, double *valor);

/* Arruma o formato da data  */
int validarDataHora(const char *s, char *saida);

/* Valida o tipo do evento */
int validarTipo(const char *s, char *saida);

/* Filtro por ID */
int eventoTemId(const Evento *e, int id);

/* Filtro por data */
int eventoNaData(const Evento *e, const char *data);

/* Comparar dois eventos para ordenacao */
int compararEventos(const Evento *a, const Evento *b);

/* Comparar dois eventos apenas pelo id */
int compararEventosPorId(const Evento *a, const Evento *b);

#endif
