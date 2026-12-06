#ifndef RANKING_H
#define RANKING_H
#include "tipos/tipos.h"
#include "constantes/constantes.h"

int descarregar_arquivo(int *tam, Usuario output[MAX_USERS]);

void ordenar_ranking();

int adicionar_usuario(Usuario novo);

int nome_ja_existe(char nome[MAX_NOME]);

#endif