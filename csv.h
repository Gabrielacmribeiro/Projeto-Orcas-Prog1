#ifndef CSV_H
#define CSV_H

#include "structs.h" // Definição de Evento

// Índice de cada coluna no cabeçalho (-1 se não existir)
typedef struct {
    int pos_id, pos_data_hora, pos_latitude, pos_longitude, pos_tipo, pos_profundidade;
} MAPA;

// Códigos de retorno do carregamento do CSV
#define CSV_OK          0
#define CSV_ERRO_ABRIR  1 // Ficheiro inexistente ou vazio
#define CSV_SEM_ID      2 // Falta a coluna id (obrigatória)
#define CSV_SEM_MEMORIA 3

// Descobre o separador mais usado no cabeçalho
char csv_encontrar_separador(const char *s);

// Mapeia as colunas pelo nome 
int csv_mapear_colunas(char *cabecalho, char sep, MAPA *m);

// Copia o campo na posição pos para dest 
int csv_obter_campo(const char *linha, char sep, int pos, char *dest, size_t tam);

// Converte uma linha do CSV num Evento
int csv_parse_evento(char linha[], char sep, const MAPA *m, Evento *e);

// Carrega os eventos válidos de um CSV para um vetor alocado em *v
int carregar_eventos(const char *nome, Evento **v, int *n);

// Igual ao anterior, mas devolve também o total de linhas de dados lidas em *lidas
int carregar_eventos_info(const char *nome, Evento **v, int *n, int *lidas);

#endif