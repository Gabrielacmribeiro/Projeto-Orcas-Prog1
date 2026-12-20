#ifndef STRUCTS_H
#define STRUCTS_H
#define TAM_DATA_HORA 20
#define TAM_TIPO      20

#define SEM_VALOR_REAL -9999.0

#define TIPO_AVISTAMENTO "Avistamento"
#define TIPO_INTERACAO   "Intera\303\247\303\243o"

typedef struct {
    int    id;
    char   data_hora[TAM_DATA_HORA];
    double latitude;
    double longitude;
    char   tipo[TAM_TIPO];
    double profundidade;
} Evento;

#endif