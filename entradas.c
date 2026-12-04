#include <stdio.h>
#include <string.h>
#include <entradas.h>
#include <ctype.h>

// Remove espacos tabs quebras de linha na string
void removeTab(char *s){

    char *ini = s;
    size_t n; // tamanho do espaço de memoria 

    //verifica espaço no inicio
    while (*ini != '\0' && isspace((unsigned char)*ini))
        ini++;
    n = strlen(ini);
    //verifica espaço no fim
    while (n > 0 && isspace((unsigned char)ini[n - 1]))
        n--;
    memmove(s, ini, n);
    s[n] = '\0';
    
}



int main (void){
    
}