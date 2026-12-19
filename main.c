#include <stdio.h>
#include <stdlib.h>
#include "entradas.h"
#include "ficheiro.h"
#include "operations.h"
#include "estatisticas.h"

#define OP_SAIR 7

/* Desenha o menu principal. */
static void mostrarMenu(void)
{
    printf("\n");
    printf("REGISTO DE EVENTOS COM ORCAS\n");
    printf(" 1- Inserir evento\n");
    printf(" 2- Editar evento \n");
    printf(" 3- Apagar evento \n");
    printf(" 4- Procurar evento\n");
    printf(" 5- Listar eventos\n");
    printf(" 6- Estatisticas\n");
    printf(" 7- Sair\n");
}

// pausa ate apertar enter
static void pausar(void)
{
    char buf[TAM_LINHA];

    printf("\nPrima ENTER para voltar ao menu...");
    lerLinha(buf, (int)sizeof(buf));
}

int main(void)
{
    int op = 0;
    int estado;

#ifdef _WIN32
    system("chcp 65001 > nul");   // UTF-8 no Windows
#endif

    // Verifica que o ficheiro existe 
    estado = fichPreparar();
    if (estado == FICH_CABECALHO_INVALIDO)
        printf("Aviso: a 1.a linha de %s nao e o cabecalho esperado.\n"
               "As opcoes que usam o ficheiro vao recusar-se a funcionar.\n",
               FICHEIRO_EVENTOS);
    else if (estado != FICH_OK)
        printf("Aviso: nao foi possivel abrir %s.\n", FICHEIRO_EVENTOS);

    do {
        mostrarMenu();
        if (!lerInteiro("Escolha uma opcao (1-7): ", 1, OP_SAIR, &op))
            op = OP_SAIR;                   
        printf("\n");

        switch (op) {
            case 1:
                inserirEvento();
                pausar();
                break;
            case 2:
                editarEvento();
                pausar();
                break;
            case 3:
                apagarEvento();
                pausar();
                break;
            case 4:
                procurarEvento();
                pausar();
                break;
            case 5:
                listarEventos();
                pausar();
                break;
            case 6:
                estatisticas();
                pausar();
                break;
            case OP_SAIR:
                printf("Fim\n");
                break;
            default:                        
                printf("Opcao invalida.\n");
                break;
        }
    } while (op != OP_SAIR);

    return 0;
}