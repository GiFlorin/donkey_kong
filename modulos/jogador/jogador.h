#ifndef JOGADOR_H
#define JOGADOR_H
#include "tipos/tipos.h"
#include "constantes/constantes.h"
#include <raylib.h>

int mover_jogador(int dir, Jogador * jogador);

int jogador_esta_no_chao(Vector2 pos_player, char mapa[MAPA_LINHAS][MAPA_COLUNAS]); // verifica se o jogador está no chao

void jogador_pula(Jogo * jogo);

void jogador_atualizar_pos_y(Jogo * jogo);

int jogador_esta_na_escada(Vector2 pos, char mapa[MAPA_LINHAS][MAPA_COLUNAS]); // checa em que parte da escada o jogador esta

int jogador_alinhar_na_escada(Vector2 *pos, char mapa[MAPA_LINHAS][MAPA_COLUNAS]); // confere o meio do jogador e encaixa na escada

void movimento_escada(int dir, Vector2 * pos_jogador, int esta_na_escada, char mapa[MAPA_LINHAS][MAPA_COLUNAS]);

int jogador_tocou_na_porta(Vector2 pos, char mapa[MAPA_LINHAS][MAPA_COLUNAS]);

#endif