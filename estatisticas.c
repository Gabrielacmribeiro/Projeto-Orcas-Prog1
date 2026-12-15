/*Este "draft" de código é para o calculo dos eventos totais registrados*/
#include <stdio.h>
int main(void){
    FILE *ficherio;
    int total = 0;
    int id;

    ficheiro =fopem("orcas.csv", "r");

    if(ficheiro==NULL){
        printf("Erro ao abrir o ficheiro.\n");
        return 1;
    }
    while(fscan(ficheiro,"%d,&id)")==1){
        total++;

    }
    
    printf("Total de eventos: %d\n",total);
    fclose(ficheiro);
    return =0;
}
