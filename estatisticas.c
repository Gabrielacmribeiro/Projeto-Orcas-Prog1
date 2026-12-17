#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "csv.h"
#include "structs.h"

void estatisticas(void){

    FILE *ficheiro;
    int total = 0;

    char cabecalho[520];
    char linha[520];
    char seperador;

    MAPA mapa;
    Evento evento;

    ficheiro = fopen("orcas_original.csv", "r");

if (ficheiro == NULL) {
    printf("Erro ao abrir o ficheiro.\n");
    return;
}

if (fgets(cabecalho, sizeof(cabecalho), ficheiro) == NULL) {
    printf("Erro ao ler o cabecalho.\n");
    fclose(ficheiro);
    return;
}

separador = csv_encontrar_separador(cabecalho);

if (csv_mapear_colunas(cabecalho, separador, &mapa) != 0) {
    printf("Erro ao identificar as colunas.\n");
    fclose(ficheiro);
    return;
}
}
