#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ficheiro.h"


int ficheiro_existe(char *nome){
    FILE *f = fopen(nome, "r");

    if(f == NULL){
        return 1;
    } else{
        fclose(f);
        return 0;
    }
}
int guardar_eventos(char *nome, Evento *v, int n){

    FILE *f = fopen(nome, "w");

    if(f == NULL){
        return 1;
    }

    fprintf(f, "id,date_time,latitude,longitude,type,depth\n");

    for(int i = 0; i < n; i++){
        fprintf(f,"%d,%s,%.6f,%.6f,%s,%.6f\n", v[i].id, v[i].data_hora, v[i].latitude, v[i].longitude, v[i].tipo, v[i].profundidade);
    }
    fclose(f);
    return 0;
}

