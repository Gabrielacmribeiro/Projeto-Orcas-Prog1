#ifndef CSV_H
#define CSV_H

#include "structs.h" //biblioteca com o EVENTO

typedef struct{

    int pos_id, pos_data_hora, pos_latitude, pos_longitude, pos_tipo, pos_profundidade;

} MAPA; // struct para confirmar as colunas, pos = posição

char csv_encontrar_separador(char *s); //vai devolver o tipo de separador como char
int csv_mapear_colunas(char *cabecalho, char sep, MAPA *m);//confirma as posicoes de cada titulo; 0 se leu todas, 1 se faltou alguma
int csv_obter_campo(char linha[], char sep, int pos, char *dest);// procura os dados na posicao mapeada
int csv_parse_evento(char linha[], char sep, MAPA *m, Evento *e);// atribui os valores ao struct Evento
int carregar_eventos(char *nome, Evento **v, int *n); // 0 = ok, 1 = nao abriu, 2 = falta coluna, 3 = sem memoria
int carregar_eventos_info(const char *nome, Evento **v, int *n, int *lidas);

#endif