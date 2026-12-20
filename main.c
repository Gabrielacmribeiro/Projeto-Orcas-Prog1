#include <stdio.h>
#include <stdlib.h>
#include "csv.h"
#include "entradas.h"
#include "ficheiro.h"
#include "operations.h"
#include "estatisticas.h"

#define OP_SAIR 7
#define FICHEIRO_EVENTOS "../orcas_original.csv"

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

// Pausa ate apertar enter.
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
    Evento *eventos = NULL;
    int total_eventos = 0;


    // Verifica se o ficheiro existe antes de tentar carregar.
    if (ficheiro_existe(FICHEIRO_EVENTOS) != 0) {
        printf("Aviso: nao foi possivel abrir %s.\n", FICHEIRO_EVENTOS);
    } else {
        estado = carregar_eventos(FICHEIRO_EVENTOS, &eventos, &total_eventos);
        if (estado != 0) {
            printf("Aviso: falha ao carregar/validar o cabecalho de %s.\n",
                   FICHEIRO_EVENTOS);
        } else {
            printf("Carregados %d eventos de %s.\n", total_eventos, FICHEIRO_EVENTOS);
        }
    }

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
                if (eventos != NULL) {
                    if (guardar_eventos(FICHEIRO_EVENTOS, eventos, total_eventos) != 0) {
                        printf("Aviso: nao foi possivel guardar %s.\n", FICHEIRO_EVENTOS);
                    }
                }
                printf("Fim\n");
                break;
            default:
                printf("Opcao invalida.\n");
                break;
        }
    } while (op != OP_SAIR);

    free(eventos);
    return 0;
}