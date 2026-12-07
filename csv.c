
/*Esse codigo aqui ta ainda totalmente incompleto mas e so para verem
os nomes das variaveis e funcoes que estou a usar para nao repetirmos ! 
ou se precisar ver nomes para usar em outro codigo*/

#include <stdio.h>
#include "csv.h"

int main(void){
    char cabeçalho[100];
    FILE *f = fopen("orcas_original.csv","r");
    if(f == NULL){
        printf("E R R O");
        return 1;
    } else{
        // vou salvar a primeira linha em cabecalho
    
    }
    
    
    
    
    csv_encontrar_separador(cabecalho);
    
    
    fclose(f);
    return 0;
}

char csv_encontrar_separador(char *s){
    int cont1 = 0, cont2 = 0;

    while(f != '\0'){
        if(f == ';')
            cont1++;
        else if(f == ',')
            cont2++;     
        f++;        
    }
    if(cont2 > cont1)
        return ',';
    else
        return ';';
}
