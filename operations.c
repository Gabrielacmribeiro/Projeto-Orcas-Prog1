#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "entradas.h"
#include "filtros.h"
#include "ficheiro.h"
#include "csv.h"
#include "operations.h"


//
static int contarCaracteres(const char *s)
{
    int n = 0;

    for (; *s != '\0'; s++)
        if (((unsigned char)*s & 0xC0) != 0x80)  //ignorar bytes de continuação
            n++;
    return n;
}

//preenche com espaços até largura
static void imprimirTexto(const char *s, int largura)
{
    int i;

    printf("%s", s);
    for (i = contarCaracteres(s); i < largura; i++)
        putchar(' ');
}

/* Real em texto com 'casas' decimais; "-" se o campo estiver vazio. */
static void realParaTexto(double v, int casas, char *buf)
{
    if (v == SEM_VALOR_REAL)
        strcpy(buf, "-");
    else
        sprintf(buf, "%.*f", casas, v);
}

void imprimirCabecalho(void)
{
    int i;

    printf("%-6s %-16s %9s %10s %-12s %10s\n",
           "ID", "Data/Hora", "Latitude", "Longitude", "Tipo", "Prof. (m)");
    for (i = 0; i < 68; i++)
        putchar('-');
    putchar('\n');
}

void imprimirEvento(const Evento *e)
{
    char dh[TAM_DATA_HORA], lat[40], lon[40], prof[40];

    /* AAAA-MM-DDThh:mm:ss -> AAAA-MM-DD hh:mm */
    if (strlen(e->data_hora) >= 16) {
        memcpy(dh, e->data_hora, 16);
        dh[16] = '\0';
        dh[10] = ' ';
    } else {
        strcpy(dh, "-");
    }
    realParaTexto(e->latitude, 4, lat);
    realParaTexto(e->longitude, 4, lon);
    realParaTexto(e->profundidade, 1, prof);

    printf("%-6d %-16s %9s %10s ", e->id, dh, lat, lon);
    imprimirTexto(e->tipo[0] != '\0' ? e->tipo : "-", 12);
    printf(" %10s\n", prof);
}


//monta a pergunta para um campo ou mostra o valor atual 
static void montarPergunta(char *msg, const char *nome, const char *atual, int edicao)
{
    if (edicao)
        sprintf(msg, "%s [%s] (ENTER mantem): ", nome, atual[0] != '\0' ? atual : "vazio");
    else
        sprintf(msg, "%s (ENTER deixa vazio): ", nome);
}


static int lerCampoReal(const char *msg, double min, double max, double *valor)
{
    char buf[TAM_LINHA];
    double v;

    for (;;) {
        printf("%s", msg);
        if (!lerLinha(buf, (int)sizeof(buf)))
            return 0;
        removeTab(buf);
        if (buf[0] == '\0')
            return 1;
        if (strToReal(buf, min, max, &v)) {
            *valor = v;
            return 1;
        }
        printf("  Valor invalido: escreva um numero entre %g e %g (ou ENTER).\n", min, max);
    }
}


static int lerCampoDataHora(const char *msg, char *dest)
{
    char buf[TAM_LINHA];

    for (;;) {
        printf("%s", msg);
        if (!lerLinha(buf, (int)sizeof(buf)))
            return 0;
        removeTab(buf);
        if (buf[0] == '\0')
            return 1;
        if (validarDataHora(buf, dest))
            return 1;
        printf("  Data/hora invalida: use AAAA-MM-DDThh:mm:ss "
               "(ex.: 2022-07-30T01:03:00) ou ENTER.\n");
    }
}


static int lerCampoTipo(const char *msg, char *dest)
{
    char buf[TAM_LINHA];

    for (;;) {
        printf("%s", msg);
        if (!lerLinha(buf, (int)sizeof(buf)))
            return 0;
        removeTab(buf);
        if (buf[0] == '\0')
            return 1;
        if (strcmp(buf, "1") == 0) {
            strcpy(dest, TIPO_AVISTAMENTO);
            return 1;
        }
        if (strcmp(buf, "2") == 0) {
            strcpy(dest, TIPO_INTERACAO);
            return 1;
        }
        if (validarTipo(buf, dest))
            return 1;
        printf("  Tipo invalido: escreva 1 (Avistamento), 2 (Interacao) ou ENTER.\n");
    }
}

// Escrever os campos do evento
static int pedirCampos(Evento *e, int edicao)
{
    char msg[160], atual[40];

    montarPergunta(msg, "Data/hora (AAAA-MM-DDThh:mm:ss)", e->data_hora, edicao);
    if (!lerCampoDataHora(msg, e->data_hora))
        return 0;

    realParaTexto(e->latitude, 4, atual);
    montarPergunta(msg, "Latitude (-90 a 90)", strcmp(atual, "-") == 0 ? "" : atual, edicao);
    if (!lerCampoReal(msg, LAT_MIN, LAT_MAX, &e->latitude))
        return 0;

    realParaTexto(e->longitude, 4, atual);
    montarPergunta(msg, "Longitude (-180 a 180)", strcmp(atual, "-") == 0 ? "" : atual, edicao);
    if (!lerCampoReal(msg, LON_MIN, LON_MAX, &e->longitude))
        return 0;

    montarPergunta(msg, "Tipo (1-Avistamento, 2-Interacao)", e->tipo, edicao);
    if (!lerCampoTipo(msg, e->tipo))
        return 0;

    realParaTexto(e->profundidade, 1, atual);
    montarPergunta(msg, "Profundidade em metros (>= 0)", strcmp(atual, "-") == 0 ? "" : atual, edicao);
    return lerCampoReal(msg, PROF_MIN, PROF_MAX, &e->profundidade);
}



// ve se o ficheiro existe pra criar
static int prepararOuAvisa(void)
{
    int r = fichPreparar();

    if (r == FICH_OK)
        return 1;
    if (r == FICH_CABECALHO_INVALIDO)
        printf("Erro: a 1.a linha de %s nao e o cabecalho esperado (%s).\n"
               "Corrija ou renomeie o ficheiro e tente de novo.\n",
               FICHEIRO_EVENTOS, CABECALHO_CSV);
    else
        printf("Erro: nao foi possivel abrir/criar %s.\n", FICHEIRO_EVENTOS);
    return 0;
}

//Ve se existe eventos
static int haEventos(void)
{
    if (!prepararOuAvisa())          
        return 0;
    if (fichTemEventos())
        return 1;
    printf("Ainda nao ha eventos registados. Use primeiro a opcao 1.\n");
    return 0;
}

//Mostra alterações
static void mostrarResultado(int r, int id, const char *sucesso)
{
    if (r == FICH_OK)
        printf("%s\n", sucesso);
    else if (r == FICH_REPETIDO)
        printf("Ja existe um evento com o id %d. Nada foi alterado.\n", id);
    else if (r == FICH_NAO_ENCONTRADO)
        printf("Nao existe nenhum evento com o id %d.\n", id);
    else if (r == FICH_CABECALHO_INVALIDO)
        printf("Erro: cabecalho invalido em %s.\n", FICHEIRO_EVENTOS);
    else
        printf("Erro ao aceder ao ficheiro. Os dados anteriores foram mantidos.\n");
}


// Inserir a partir de um ficheiro csv
static void inserirDeCSV(void)
{
    char nome[TAM_LINHA];
    int lidas = 0, inseridas = 0, repetidas = 0, invalidas = 0;
    size_t n;

    printf("Nome do ficheiro csv: ");
    if (!lerLinha(nome, (int)sizeof(nome)))
        return;
    removeTab(nome);
    n = strlen(nome);
    if (n >= 2 && nome[0] == '"' && nome[n - 1] == '"') {   
        nome[n - 1] = '\0';
        memmove(nome, nome + 1, n - 1);
    }
    if (nome[0] == '\0') {
        printf("Nenhum nome indicado. Operacao cancelada.\n");
        return;
    }
    if (!importarCSV(nome, &lidas, &inseridas, &repetidas, &invalidas)) {
        printf("Erro: nao foi possivel abrir o ficheiro \"%s\".\n", nome);
        return;
    }
    printf("Importacao concluida: %d linha(s) lida(s), %d inserida(s), "
           "%d repetida(s) (ignoradas), %d invalida(s) (ignoradas).\n",
           lidas, inseridas, repetidas, invalidas);
}

// Inserir digitando
static void inserirDoTeclado(void)
{
    Evento e;
    int r;

    eventoLimpar(&e);
    if (!lerInteiro("Id do evento (obrigatorio, inteiro positivo): ", 1, INT_MAX, &e.id))
        return;
    if (fichIdExiste(e.id)) {
        printf("Ja existe um evento com o id %d. Nada foi inserido.\n", e.id);
        return;
    }
    printf("Os restantes campos sao opcionais.\n");
    if (!pedirCampos(&e, 0))
        return;
    r = fichAdicionar(&e);
    mostrarResultado(r, e.id, "Evento inserido com sucesso.");
}

//Pergunta qual tipo de inserção
void inserirEvento(void)
{
    char buf[TAM_LINHA];

    if (!prepararOuAvisa())
        return;
    for (;;) {
        printf("A) Inserir a partir de um ficheiro csv\n"
               "B) Inserir pelo teclado\n"
               "Escolha (A/B): ");
        if (!lerLinha(buf, (int)sizeof(buf)))
            return;
        removeTab(buf);
        if (buf[0] != '\0' && buf[1] == '\0' && (tolower((unsigned char)buf[0]) == 'a'
                                                 || tolower((unsigned char)buf[0]) == 'b'))
            break;
        printf("  Opcao invalida: escreva A ou B.\n");
    }
    if (tolower((unsigned char)buf[0]) == 'a')
        inserirDeCSV();
    else
        inserirDoTeclado();
}

//Editar evento
void editarEvento(void)
{
    Evento e;
    int id, r;

    if (!haEventos())
        return;
    if (!lerInteiro("Id do evento a editar: ", 1, INT_MAX, &id))
        return;
    if (!fichProcurarId(id, &e)) {
        printf("Nao existe nenhum evento com o id %d.\n", id);
        return;
    }
    printf("\nEvento atual:\n");
    imprimirCabecalho();
    imprimirEvento(&e);
    printf("\nNovos dados (ENTER mantem o valor atual; o id nao pode ser alterado).\n");
    if (!pedirCampos(&e, 1))
        return;
    r = fichSubstituir(&e);
    mostrarResultado(r, id, "Evento editado com sucesso (passou para o fim do ficheiro).");
}

//Apagar evento
void apagarEvento(void)
{
    Evento e;
    int id, r, sim;

    if (!haEventos())
        return;
    if (!lerInteiro("Id do evento a apagar: ", 1, INT_MAX, &id))
        return;
    if (!fichProcurarId(id, &e)) {
        printf("Nao existe nenhum evento com o id %d.\n", id);
        return;
    }
    imprimirCabecalho();
    imprimirEvento(&e);
    if (!lerDecisao("Tem a certeza que quer apagar este evento? (s/n): ", &sim))
        return;
    if (!sim) {
        printf("Operacao cancelada. Nada foi apagado.\n");
        return;
    }
    r = fichApagar(id);
    mostrarResultado(r, id, "Evento apagado com sucesso.");
}

//Procurar evento
void procurarEvento(void)
{
    FILE *f;
    Evento e;
    int modo, id, achou = 0;
    char data[11];

    if (!haEventos())
        return;
    printf("1. Procurar por id\n2. Procurar por data\n");
    if (!lerInteiro("Escolha (1/2): ", 1, 2, &modo))
        return;

    if (modo == 1) {
        if (!lerInteiro("Id (inteiro positivo): ", 1, INT_MAX, &id))
            return;
        if (fichProcurarId(id, &e)) {
            imprimirCabecalho();
            imprimirEvento(&e);
        } else {
            printf("Nao existe nenhum evento com o id %d.\n", id);
        }
        return;
    }

    if (!ler_data("Data (AAAA-MM-DD): ", data))
        return;
    f = abrirEventos();
    if (f == NULL) {
        printf("Erro: nao foi possivel abrir %s.\n", FICHEIRO_EVENTOS);
        return;
    }
    while (proximoEvento(f, &e)) {
        if (eventoNaData(&e, data)) {
            if (!achou)
                imprimirCabecalho();
            imprimirEvento(&e);
            achou++;
        }
    }
    fclose(f);
    if (achou)
        printf("%d evento(s) encontrado(s) em %s.\n", achou, data);
    else
        printf("Nao ha eventos na data %s.\n", data);
}

//listar
void listarEventos(void)
{
    FILE *f;
    Evento e;
    int total = 0;

    if (!haEventos())
        return;
    f = abrirEventos();
    if (f == NULL) {
        printf("Erro: nao foi possivel abrir %s.\n", FICHEIRO_EVENTOS);
        return;
    }
    imprimirCabecalho();
    while (proximoEvento(f, &e)) {
        imprimirEvento(&e);
        total++;
    }
    fclose(f);
    printf("Total: %d evento(s).\n", total);
}