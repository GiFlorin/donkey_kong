#ifndef RANKING_H
#define RANKING_H
#include "tipos/tipos.h"
#include "constantes/constantes.h"

void inicializar_ranking();

int descarregar_arquivo(int *tam, Usuario output[MAX_USERS]);

void ordenar_ranking();

int adicionar_usuario(Usuario novo);

int nome_ja_existe(char nome[MAX_NOME]);

int pontuacao_minima(int pontuacao);

#endif