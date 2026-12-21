#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "entradas.h"
#include "filtros.h"
#include "ficheiro.h"
#include "csv.h"
#include "abb.h"
#include "operations.h"


/* */
static int contarCaracteres(const char *s)
{
    int n = 0;

    for (; *s != '\0'; s++)
        if (((unsigned char)*s & 0xC0) != 0x80) /* ignorar bytes de continuação */
            n++;
    return n;
}

/* preenche com espaços até largura */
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


/* monta a pergunta para um campo ou mostra o valor atual */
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

/* Escrever os campos do evento */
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



/* ==== */
/*          Apoio: pesquisa, gravacao e mensagens (dados em memoria)  */
/* ==== */

/* Posicao do evento com este id em v, ou -1 se nao existir. */
static int indiceDoId(const Evento *v, int n, int id)
{
    int i;

    for (i = 0; i < n; i++)
        if (eventoTemId(&v[i], id))
            return i;
    return -1;
}

/* Proximo id livre: maior id existente + 1 (1 se ainda nao houver eventos).
   Devolve 0 quando o maior id ja e INT_MAX e nao ha como somar. */
static int proximoId(const Evento *v, int n)
{
    int i, maior = 0;

    for (i = 0; i < n; i++)
        if (v[i].id > maior)
            maior = v[i].id;
    if (maior >= INT_MAX)
        return 0;
    return maior + 1;
}

/* Compara os cinco campos do evento (o id fica de fora: quem chama ja sabe
   que os ids coincidem). Os valores chegam aqui ja normalizados pelo
   csv_parse_evento, por isso o texto em bruto do CSV nao influencia. */
static int eventosIguais(const Evento *a, const Evento *b)
{
    return strcmp(a->data_hora, b->data_hora) == 0
           && a->latitude == b->latitude
           && a->longitude == b->longitude
           && strcmp(a->tipo, b->tipo) == 0
           && a->profundidade == b->profundidade;
}

/* Grava os n eventos de v em orcas.csv (via orcas.tmp). Chamada depois de
   cada alteracao, para o ficheiro ter sempre os dados corretos. */
static void gravar(const Evento *v, int n)
{
    if (guardar_eventos(FICHEIRO_EVENTOS, v, n) != 0)
        printf("Aviso: nao foi possivel gravar %s. A alteracao so existe em memoria.\n",
               FICHEIRO_EVENTOS);
}

/* Opcoes 2 a 6: so avancam se existir pelo menos um evento. */
int haEventos(int n)
{
    if (n > 0)
        return 1;
    printf("Ainda nao ha eventos registados. Use primeiro a opcao 1.\n");
    return 0;
}

/* Ordena v com uma ABB (abb.c): insere os eventos na arvore (baralhados, para
   ficar equilibrada) e copia-os de volta em-ordem. O criterio vem no
   comparador: compararEventos (data/hora) ou compararEventosPorId (id).
   Devolve 1 se a ordem mudou, 0 se ja estava ordenado e -1 se faltou memoria. */
int ordenarEventos(Evento *v, int n, int porId)
{
    NoABB *raiz = NULL;
    Evento *copia;
    CmpEvento cmp = porId ? compararEventosPorId : compararEventos;
    int i, pos = 0, mudou = 0;

    for (i = 1; i < n; i++)
        if (cmp(&v[i - 1], &v[i]) > 0)
            mudou = 1;

    copia = (Evento *)malloc((n > 0 ? n : 1) * sizeof(Evento));
    if (copia == NULL)
        return -1;
    memcpy(copia, v, n * sizeof(Evento));
    abbBaralhar(copia, n);
    for (i = 0; i < n; i++) {
        if (!abbInserirCmp(&raiz, &copia[i], cmp)) {
            abbLibertar(&raiz);
            free(copia);
            return -1;
        }
    }
    abbEmOrdem(raiz, v, &pos);          /* percurso em-ordem = ordem do criterio */
    abbLibertar(&raiz);
    free(copia);
    return mudou;
}

/* ==== */
/*                    Opcao 1 - Inserir                    */
/* ==== */

/* Acrescenta m eventos de novos a *v. Se o id ja existir:
   - e os cinco campos forem iguais -> e o mesmo registo, conta em *repetidas e ignora;
   - e algum campo diferir -> e outro evento, entra com o proximo id livre e conta em *renumeradas.
   Devolve quantos foram inseridos (-1 se faltar memoria). */
static int juntarEventos(Evento **v, int *n, const Evento *novos, int m,
                         int *repetidas, int *renumeradas)
{
    Evento *tmp;
    int i, idx, inseridos = 0, novo_id;

    *repetidas = 0;
    *renumeradas = 0;
    if (m == 0)
        return 0;
    tmp = (Evento *)realloc(*v, (*n + m) * sizeof(Evento));
    if (tmp == NULL)
        return -1;
    *v = tmp;
    for (i = 0; i < m; i++) {
        idx = indiceDoId(*v, *n, novos[i].id);
        if (idx < 0) {                       /* id livre: entra como vem */
            (*v)[*n] = novos[i];
            (*n)++;
            inseridos++;
            continue;
        }
        if (eventosIguais(&(*v)[idx], &novos[i])) {   /* copia exata: ignora */
            (*repetidas)++;
            continue;
        }
        novo_id = proximoId(*v, *n);          /* id ocupado por outro evento */
        if (novo_id == 0) {                   /* ja nao ha ids disponiveis */
            (*repetidas)++;
            continue;
        }
        (*v)[*n] = novos[i];
        (*v)[*n].id = novo_id;
        (*n)++;
        inseridos++;
        (*renumeradas)++;
    }
    return inseridos;
}

/* 1A: pede o nome do ficheiro e importa-o. */
static void inserirDeCSV(Evento **v, int *n)
{
    char nome[TAM_LINHA];
    Evento *novos = NULL;
    int m = 0, lidas = 0, repetidas = 0, renumeradas = 0, inseridas, r;
    size_t len;

    printf("Nome do ficheiro csv: ");
    if (!lerLinha(nome, (int)sizeof(nome)))
        return;
    removeTab(nome);
    len = strlen(nome);
    if (len >= 2 && nome[0] == '"' && nome[len - 1] == '"') {   /* caminho colado com aspas */
        nome[len - 1] = '\0';
        memmove(nome, nome + 1, len - 1);
    }
    if (nome[0] == '\0') {
        printf("Nenhum nome indicado. Operacao cancelada.\n");
        return;
    }

    r = carregar_eventos_info(nome, &novos, &m, &lidas);
    if (r == 1) {
        printf("Erro: nao foi possivel abrir/ler o ficheiro \"%s\" (ou esta vazio).\n", nome);
        return;
    }
    if (r == 2) {
        printf("Erro: o ficheiro \"%s\" nao tem a coluna id. Nada foi importado.\n", nome);
        return;
    }
    if (r != 0) {
        printf("Erro: memoria insuficiente para importar o ficheiro.\n");
        return;
    }

    inseridas = juntarEventos(v, n, novos, m, &repetidas, &renumeradas);
    free(novos);
    if (inseridas < 0) {
        printf("Erro: memoria insuficiente para importar o ficheiro.\n");
        return;
    }
    if (inseridas > 0)
        gravar(*v, *n);
    printf("Importacao concluida: %d linha(s) lida(s), %d inserida(s) "
           "(%d com id novo por colisao), %d repetida(s) (ignoradas), "
           "%d invalida(s) (ignoradas).\n",
           lidas, inseridas, renumeradas, repetidas, lidas - m);
}

/* 1B: pede os dados pelo teclado; o id e atribuido automaticamente. */
static void inserirDoTeclado(Evento **v, int *n)
{
    Evento e, *tmp;
    int id;

    id = proximoId(*v, *n);
    if (id == 0) {
        printf("Erro: o id maximo (%d) ja foi atingido. Nada foi inserido.\n", INT_MAX);
        return;
    }
    eventoLimpar(&e);
    e.id = id;
    printf("Id atribuido automaticamente: %d\n", e.id);
    printf("Os restantes campos sao opcionais.\n");
    if (!pedirCampos(&e, 0))
        return;
    tmp = (Evento *)realloc(*v, (*n + 1) * sizeof(Evento));
    if (tmp == NULL) {
        printf("Erro: memoria insuficiente. Nada foi inserido.\n");
        return;
    }
    *v = tmp;
    (*v)[*n] = e;
    (*n)++;
    gravar(*v, *n);
    printf("Evento inserido com sucesso (id %d).\n", e.id);
}

/* Pergunta qual o tipo de insercao */
void inserirEvento(Evento **v, int *n)
{
    char buf[TAM_LINHA];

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
        inserirDeCSV(v, n);
    else
        inserirDoTeclado(v, n);
}

/* ==== */
/*                  Opcoes 2, 3, 4 e 5 - Editar, apagar, ...          */
/* ==== */

/* Editar: remove o evento antigo e coloca o novo no fim (como o enunciado pede) */
void editarEvento(Evento *v, int n)
{
    Evento e;
    int id, idx;

    if (!haEventos(n))
        return;
    if (!lerInteiro("Id do evento a editar: ", 1, INT_MAX, &id))
        return;
    idx = indiceDoId(v, n, id);
    if (idx < 0) {
        printf("Nao existe nenhum evento com o id %d.\n", id);
        return;
    }
    e = v[idx];
    printf("\nEvento atual:\n");
    imprimirCabecalho();
    imprimirEvento(&e);
    printf("\nNovos dados (ENTER mantem o valor atual; o id nao pode ser alterado).\n");
    if (!pedirCampos(&e, 1))
        return;
    memmove(&v[idx], &v[idx + 1], (n - idx - 1) * sizeof(Evento));   /* tira o antigo */
    v[n - 1] = e;                    /* novo no fim */
    gravar(v, n);
    printf("Evento editado com sucesso (passou para o fim do ficheiro).\n");
}

/* Apagar: confirma, tira do vetor e regrava o ficheiro via orcas.tmp */
void apagarEvento(Evento *v, int *n)
{
    int id, idx, sim;

    if (!haEventos(*n))
        return;
    if (!lerInteiro("Id do evento a apagar: ", 1, INT_MAX, &id))
        return;
    idx = indiceDoId(v, *n, id);
    if (idx < 0) {
        printf("Nao existe nenhum evento com o id %d.\n", id);
        return;
    }
    imprimirCabecalho();
    imprimirEvento(&v[idx]);
    if (!lerDecisao("Tem a certeza que quer apagar este evento? (s/n): ", &sim))
        return;
    if (!sim) {
        printf("Operacao cancelada. Nada foi apagado.\n");
        return;
    }
    memmove(&v[idx], &v[idx + 1], (*n - idx - 1) * sizeof(Evento));
    (*n)--;
    gravar(v, *n);
    printf("Evento apagado com sucesso.\n");
}

/* Procurar por id ou por data */
void procurarEvento(const Evento *v, int n)
{
    int modo, id, idx, i, achou = 0;
    char data[11];

    if (!haEventos(n))
        return;
    printf("1. Procurar por id\n2. Procurar por data\n");
    if (!lerInteiro("Escolha (1/2): ", 1, 2, &modo))
        return;

    if (modo == 1) {
        if (!lerInteiro("Id (inteiro positivo): ", 1, INT_MAX, &id))
            return;
        idx = indiceDoId(v, n, id);
        if (idx >= 0) {
            imprimirCabecalho();
            imprimirEvento(&v[idx]);
        } else {
            printf("Nao existe nenhum evento com o id %d.\n", id);
        }
        return;
    }

    if (!ler_data("Data (AAAA-MM-DD): ", data))
        return;
    for (i = 0; i < n; i++) {
        if (eventoNaData(&v[i], data)) {
            if (!achou)
                imprimirCabecalho();
            imprimirEvento(&v[i]);
            achou++;
        }
    }
    if (achou)
        printf("%d evento(s) encontrado(s) em %s.\n", achou, data);
    else
        printf("Nao ha eventos na data %s.\n", data);
}

/* Listar: pergunta o criterio, ordena com a ABB, grava a nova ordem e mostra */
void listarEventos(Evento *v, int n)
{
    int i, r, modo;

    if (!haEventos(n))
        return;
    printf("1. Ordenar por data/hora\n2. Ordenar por id\n");
    if (!lerInteiro("Escolha (1/2): ", 1, 2, &modo))
        return;
    r = ordenarEventos(v, n, modo == 2);
    if (r < 0) {
        printf("Aviso: memoria insuficiente para ordenar; lista sem ordenar.\n\n");
    } else {
        if (r > 0)
            gravar(v, n);               /* o ficheiro fica tambem na nova ordem */
        printf("Eventos ordenados por %s (ABB).\n\n", modo == 2 ? "id" : "data/hora");
    }
    imprimirCabecalho();
    for (i = 0; i < n; i++)
        imprimirEvento(&v[i]);
    printf("Total: %d evento(s).\n", n);
}