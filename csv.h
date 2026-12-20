#ifndef CSV_H
#define CSV_H

<<<<<<< HEAD
#include "structs.h" //biblioteca com o EVENTO

typedef struct{
=======
#include "structs.h" // Definição de Evento
>>>>>>> 34647cf1ca7ab27a0d9e315381c4a67a8806ed50

// Índice de cada coluna no cabeçalho (-1 se não existir)
typedef struct {
    int pos_id, pos_data_hora, pos_latitude, pos_longitude, pos_tipo, pos_profundidade;
<<<<<<< HEAD

} MAPA; // struct para confirmar as colunas, pos = posição

char csv_encontrar_separador(char *s); //vai devolver o tipo de separador como char
int csv_mapear_colunas(char *cabecalho, char sep, MAPA *m);//confirma as posicoes de cada titulo; 0 se leu todas, 1 se faltou alguma
int csv_obter_campo(char linha[], char sep, int pos, char *dest);// procura os dados na posicao mapeada
int csv_parse_evento(char linha[], char sep, MAPA *m, Evento *e);// atribui os valores ao struct Evento
int carregar_eventos(char *nome, Evento **v, int *n); // 0 = ok, 1 = nao abriu, 2 = falta coluna, 3 = sem memoria
=======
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
>>>>>>> 34647cf1ca7ab27a0d9e315381c4a67a8806ed50
int carregar_eventos_info(const char *nome, Evento **v, int *n, int *lidas);

#endif