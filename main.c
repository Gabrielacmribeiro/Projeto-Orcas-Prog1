#include <stdio.h>
#include <stdlib.h>

#include "csv.h"


int main(void){
    Evento *eventos = NULL;
    char nome_ficheiro[] = "../orcas_original.csv"; 
    int conf_dados, total;

    conf_dados = carregar_eventos(nome_ficheiro, &eventos, &total);

    if(conf_dados != 0){
        printf("E R R O");
        return 1;
    }
    printf("%d", total);

    free(eventos);
    return 0;
}
