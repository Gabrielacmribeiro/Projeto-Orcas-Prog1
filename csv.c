#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "csv.h"


char csv_encontrar_separador(char *s){ //encontra o tipo de separador se e ',' ou ';'
    int cont1 = 0, cont2 = 0;
    while(*s != '\0'){
        if(*s == ';')
            cont1++;
        if(*s == ',')
            cont2++;     
        s++;        
    }
    if(cont2 > cont1)
        return ',';
    else
        return ';';
}

int csv_mapear_colunas(char *cabecalho, char sep, MAPA *m){ // confirma se encontrou todos os titulos que queremos, e devolve 0 se tudo tiver okay 1 se nao achar pelo menos 1
    m->pos_id = -1; m->pos_data_hora = -1; m->pos_latitude = -1; m->pos_longitude = -1; m->pos_tipo = -1; m->pos_profundidade = -1;
    int pos = 0, comp, verif = 0;
    char *inicio = cabecalho, *fim;

    fim = strchr(cabecalho, '\r');
    if(fim != NULL){
        *fim = '\0';
    }
    fim = strchr(cabecalho, '\n');
    if(fim != NULL){
        *fim = '\0';
    }
    while(inicio != NULL){
        fim = strchr(inicio, sep);
        if(fim != NULL){
            comp = fim - inicio;
        } else {
            comp = strlen(inicio);
        }
        if(comp == 2 && strncmp(inicio, "id", comp) == 0){
            m->pos_id = pos;
        }
        else if(comp == 9 && strncmp(inicio, "date_time", comp) == 0){
            m->pos_data_hora = pos;
        }
        else if(comp == 8 && strncmp(inicio, "latitude", comp) == 0){
            m->pos_latitude = pos;
        }
        else if(comp == 9 && strncmp(inicio, "longitude", comp) == 0){
            m->pos_longitude = pos;
        }
        else if(comp == 4 && strncmp(inicio, "type", comp) == 0){
            m->pos_tipo = pos;
        }
        else if(comp == 5 && strncmp(inicio, "depth", comp) == 0){
            m->pos_profundidade = pos;
        }
        if(fim != NULL){
            inicio = fim + 1;
        } else {
            inicio = NULL;
        }        
        pos++;
    }
    if(m->pos_id == -1){
        printf("A coluna id nao foi encontrada !\n");
        verif++;
    }
    if(m->pos_data_hora == -1){
        printf("A coluna data_hora nao foi encontrada !\n");
        verif++;
    }
    if(m->pos_latitude == -1){
        printf("A coluna latitude nao foi encontrada !\n");
        verif++;
    }
    if(m->pos_longitude == -1){
        printf("A coluna longitude nao foi encontrada !\n");
        verif++;
    }
    if(m->pos_tipo == -1){
        printf("A coluna tipo nao foi encontrada !\n");
        verif++;
    }
    if(m->pos_profundidade == -1){
        printf("A coluna profundidade nao foi encontrada !\n");
        verif++;
    }
    if(verif != 0){
        return 1;
    } else{
        return 0;
    }
}

int csv_obter_campo(char linha[], char sep, int pos, char *dest){ // vai procurar os dados que queremos de acordo coma posicao que atribuimos do mapear coluna

    char *p = linha, *fim;
    int comp;

    for(int i = 0; i < pos; i++){
        p = strchr(p, sep);
        if(p == NULL){
            return 1;
        }
        p++;
    }

    fim = strchr(p, sep);
    if(fim != NULL){
        comp = fim - p;
    } else{
        comp = strlen(p);
    }

    strncpy(dest, p, comp);
    dest[comp] = '\0';

    return 0;
}

int csv_parse_evento(char linha[], char sep, MAPA *m, Evento *e){ // aqui via ser onde atribuiremos o valor dos dados no structs.h

    char *fim, texto[64];
    int cmpvalido = 0;

    fim = strchr(linha, '\r');
    if(fim != NULL){
        *fim = '\0';
    }
    fim = strchr(linha, '\n');
    if(fim != NULL){
        *fim = '\0';
    }

    cmpvalido = csv_obter_campo(linha, sep, m->pos_id, texto);
    if(cmpvalido == 0){
        e->id = atoi(texto);
    } else{
        return 1;
    }
    cmpvalido = csv_obter_campo(linha, sep, m->pos_data_hora, texto);
    if(cmpvalido == 0){
        strcpy(e->data_hora, texto);
    } else{
        return 1;
    }
    cmpvalido = csv_obter_campo(linha, sep, m->pos_latitude, texto);
    if(cmpvalido == 0){
        e->latitude = atof(texto);
    } else{
        return 1;
    }
    cmpvalido = csv_obter_campo(linha, sep, m->pos_longitude, texto);
    if(cmpvalido == 0){
        e->longitude = atof(texto);
    } else{
        return 1;
    }
    cmpvalido = csv_obter_campo(linha, sep, m->pos_tipo, texto);
    if(cmpvalido == 0){
        strcpy(e->tipo, texto);
    } else{
        return 1;
    }
    cmpvalido = csv_obter_campo(linha, sep, m->pos_profundidade, texto);
    if(cmpvalido == 0){
        if(texto[0] == 'n' || texto[0] == 'N'){
            e->profundidade = -1;
        } else {
            e->profundidade = atof(texto);
        }   
    } else{
        return 1;
    }
    return 0;
}

int carregar_eventos(char *nome, Evento **v, int *n){
    Evento temporario, *tmp; // !!
    MAPA mapa;
    char cabecalho[520], separador, linha[520];
    int confirmacao_menu = 0, capacidade = 100;
    
    FILE *f = fopen(nome,"r"); //nome fica "../orcas_original.csv" no meu vscode ele abre um pasta de output nao sei se e igual confirmar no de vocespor isso o ../
    
    if(f == NULL){ // Verifica se conseguiu abrir o ficheiro
        printf("E R R O");
        return 1;
    } else{
        if(fgets(cabecalho, sizeof(cabecalho), f) == NULL){ // Se abriu o ficheiro, le a primeira linha e salva em cabecalho(primeira linha = titulos)
            printf("E R R O");
            fclose(f);
            return 1;
        }
    }
    
    separador = csv_encontrar_separador(cabecalho);
    confirmacao_menu = csv_mapear_colunas(cabecalho, separador, &mapa);
    
    if(confirmacao_menu != 0){
        printf("E R R O");
        fclose(f);
        return confirmacao_menu;
    }
    
    // alocando memoria dinamica depois de verificar se o ficheiro esta okay e os tratamentos dele tbm foram confirmados
    *v = malloc(capacidade * sizeof(Evento));
    if(*v == NULL){
        fclose(f);
        return 1;
    }
    *n = 0;

    while(fgets(linha, sizeof(linha), f) != NULL){

        if(csv_parse_evento(linha, separador, &mapa, &temporario) != 0){
            continue;
        }

        if(*n == capacidade){ // !!
            tmp = realloc(*v, capacidade * 2 * sizeof(Evento)); // !!
            if(tmp == NULL){
                fclose(f);
                free(*v);
                return 1;
            }
            *v = tmp;
            capacidade = capacidade * 2;
        }
        (*v)[*n] = temporario; // !!
        (*n)++; // !!
    }

    fclose(f);
    int lidas;
    return carregar_eventos_info(nome, v, n, &lidas); // !!

}