#ifndef RENDER_H
#define RENDER_H
#include <raylib.h>
#include "tipos/tipos.h"
#include "constantes/constantes.h"

void desenhar_mapa(char map[MAPA_LINHAS][MAPA_COLUNAS]); // desenhar o mapa com base na matriz do mapa

void desenhar_jogador(Vector2 pos, Texture2D textura, int frame, Direcao direcao);

void desenhar_inimigos(Inimigo inimigos[MAX_INIMIGOS], int n_inimigos);

void desenhar_jogo(Jogo jogo, Texture2D textura_jogador);

void desenhar_menu(Texture2D fundoMenu);

void desenhar_tela_perdeu(Ambiente * ambiente);

void desenhar_tela_ganhou(Ambiente * ambiente);

void desenhar_pausa (Ambiente *ambiente, Texture2D textura_jogador);

void desenhar_tela_nome(Ambiente * ambiente);

#endif