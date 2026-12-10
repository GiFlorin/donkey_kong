#ifndef ANIMACOES_H
#define ANIMACOES_H
#include "constantes/constantes.h"
#include "tipos/tipos.h"

extern const DefinicaoAnimacao DEFINICOES_ANIMACAO[QTD_ANIMACOES]; 

void atualizar_animacao_jogador(Jogo *jogo);

void avancar_frame_animacao(Jogador *jogador);

#endif

