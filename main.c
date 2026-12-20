#include <stdio.h>
#include <stdlib.h>
#include "entradas.h"
#include "csv.h"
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

/* Pausa ate apertar enter. */
static void pausar(void)
{
    char buf[TAM_LINHA];

    printf("\nPrima ENTER para voltar ao menu...");
    lerLinha(buf, (int)sizeof(buf));
}

/* Carrega os eventos de orcas.csv (se existir) para o vetor. Se o ficheiro
   existir mas nao puder ser lido, guarda-o como orcas.bak para nao o perder. */
static void carregarDados(Evento **eventos, int *total)
{
    int estado, lidas = 0;

    *eventos = NULL;
    *total = 0;
    ficheiro_recuperar();                    /* troca interrompida: recupera orcas.tmp */
    if (ficheiro_existe(FICHEIRO_EVENTOS) != 0) {
        /* nao existe: cria-o so com o cabecalho */
        if (guardar_eventos(FICHEIRO_EVENTOS, NULL, 0) != 0)
            printf("Aviso: nao foi possivel criar %s.\n", FICHEIRO_EVENTOS);
        return;
    }
    estado = carregar_eventos_info(FICHEIRO_EVENTOS, eventos, total, &lidas);
    if (estado != 0) {
        printf("Aviso: nao foi possivel ler %s; foi guardado como orcas.bak.\n",
               FICHEIRO_EVENTOS);
        remove("orcas.bak");
        rename(FICHEIRO_EVENTOS, "orcas.bak");
        free(*eventos);
        *eventos = NULL;
        *total = 0;
        guardar_eventos(FICHEIRO_EVENTOS, NULL, 0);   /* novo orcas.csv so com o cabecalho */
        return;
    }
    printf("Carregados %d eventos de %s.\n", *total, FICHEIRO_EVENTOS);
    if (lidas > *total)
        printf("Aviso: %d linha(s) invalida(s) de %s foram ignoradas.\n",
               lidas - *total, FICHEIRO_EVENTOS);
}

int main(void)
{
    int op = 0;
    Evento *eventos = NULL;
    int total = 0;

    carregarDados(&eventos, &total);

    do {
        mostrarMenu();
        if (!lerInteiro("Escolha uma opcao (1-7): ", 1, OP_SAIR, &op))
            op = OP_SAIR;                 /* entrada fechada (Ctrl+Z): sair */
        printf("\n");

        switch (op) {
            case 1:
                inserirEvento(&eventos, &total);
                pausar();
                break;
            case 2:
                editarEvento(eventos, total);
                pausar();
                break;
            case 3:
                apagarEvento(eventos, &total);
                pausar();
                break;
            case 4:
                procurarEvento(eventos, total);
                pausar();
                break;
            case 5:
                listarEventos(eventos, total);
                pausar();
                break;
            case 6:
                if (haEventos(total))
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

    free(eventos);
    return 0;
}