#ifndef CSV_H
#define CSV_H

#include "structs.h" //biblioteca com o EVENTO

typedef struct{   

    int pos_id, pos_data_hora, pos_latitude, pos_longitude, pos_tipo, pos_profundidade;
    
} MAPA; // struct para confirmar as colunas, pos = posição 

char csv_encontrar_separador(char *s); //vai devolver o tipo de separador como char 
int csv_mapear_colunas(char *cabecalho, char sep, MAPA *m);//vai confirmar as posicoes de cada titulo e retorna 0 se conseguiu ler todas, retorna 1 se nao achou alguma coluna e nao acessa o menu 
int csv_obter_campo(char linha[], char sep, int pos, char *dest);// vai procurar os dados que queremos de acordo coma posicao que atribuimos do mapear coluna
int csv_parse_evento(char linha[], char sep, MAPA *m, Evento *e);// aqui via ser onde atribuiremos o valor dos dados no structs.h
int carregar_eventos(char *nome, Evento **v, int *n); //vai carregar os dados no struct Eventos utilizando todas as confirmacoes acima 
int carregar_eventos_info(const char *nome, Evento **v, int *n, int *lidas);
 
#endif
