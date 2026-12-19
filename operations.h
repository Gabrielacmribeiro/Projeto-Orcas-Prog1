#ifndef OPERATIONS_H
#define OPERATIONS_H

#include "structs.h"

//Opções do menu principal
void inserirEvento(void);    // 1 - inserir dados
void editarEvento(void);     // 2 - editar por id
void apagarEvento(void);     // 3 - apagar por id
void procurarEvento(void);   // 4 - procurar por id ou por data
void listarEventos(void);    // 5 - listar todos

// Tabela de eventos 
void imprimirCabecalho(void);
void imprimirEvento(const Evento *e);

#endif