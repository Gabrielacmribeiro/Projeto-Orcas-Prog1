#include <stdio.h>
#include <stdlib.h>

#include "csv.h"
#include "ficheiro.h"


int main(void){
    Evento *eventos = NULL;
    char nome_ficheiro[] = "orcas_original.csv", nome_ficheiro_novo[] = "orcas.csv"; 
    int conf_dados, total;

    conf_dados = carregar_eventos(nome_ficheiro, &eventos, &total);
    if(conf_dados != 0){
        printf("E R R O\n");
        return 1;
    }
    printf("%d\n", total);

    conf_dados = ficheiro_existe(nome_ficheiro_novo);
    if(conf_dados != 0){
        conf_dados = guardar_eventos(nome_ficheiro_novo, eventos, total);
        printf("ficheiro criado\n");
        if(conf_dados != 0){
            printf("E R R O\n");
            return 1;
        }
    }
    printf("ficheiro ja existe\n");
    free(eventos);
    return 0;
}
