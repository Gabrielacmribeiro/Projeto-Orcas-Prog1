#ifndef CSV_H
#define CSV_H

#include "structs.h" //biblioteca com o EVENTO

typedef struct{   

    int pos_id, pos_data_hora, pos_latitude, pos_longitude, pos_tipo, pos_profundidade;
    
} MAPA; // struct para confirmar as colunas, pos = posição 

char csv_encontrar_separador(char *s); //vai devolver o tipo de separador como char
MAPA csv_mapear_colunas(char *cabecalho, char sep); //vai confirmar as posicoes de cada titulo

    
#endif
