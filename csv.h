#ifndef CSV_H
#define CSV_H

#include <stddef.h>
#include "structs.h" /* biblioteca com o EVENTO */

/* Codigos de retorno de carregar_eventos / carregar_eventos_info */
#define CSV_OK           0
#define CSV_ERRO_ABRIR   1
#define CSV_ERRO_COLUNA  2
#define CSV_ERRO_MEMORIA 3

typedef struct{

    int pos_id, pos_data_hora, pos_latitude, pos_longitude, pos_tipo, pos_profundidade;

} MAPA; /* struct para confirmar as colunas, pos = posição */

char csv_encontrar_separador(const char *s); /* devolve o separador mais frequente do cabecalho */
int csv_mapear_colunas(const char *cabecalho, char sep, MAPA *m); /* 0 se achou o id, 1 se nao */
int csv_obter_campo(const char *linha, char sep, int pos, char *dest, size_t tam); /* 0 ok, 1 nao existe, 2 truncado */
int csv_parse_evento(char linha[], char sep, const MAPA *m, Evento *e); /* 0 ok, 1 linha invalida */
int carregar_eventos(char *nome, Evento **v, int *n); /* 0 = ok, 1 = nao abriu, 2 = falta coluna, 3 = sem memoria */
int carregar_eventos_info(const char *nome, Evento **v, int *n, int *lidas);

#endif