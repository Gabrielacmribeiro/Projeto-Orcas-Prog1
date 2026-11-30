#ifndef STRUCTS_H
#define STRUCTS_H

typedef struct {
    int    id;                      
    char   data_hora[20];  
    double latitude;                 
    double longitude;                
    char   tipo[20];           
    double profundidade;             
} Evento;

#endif