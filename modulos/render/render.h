#ifndef RENDER_H
#define RENDER_H
#include <raylib.h>
#include "tipos/tipos.h"
#include "constantes/constantes.h"

void desenhar_mapa(char map[MAPA_LINHAS][MAPA_COLUNAS], Texture2D textura_chao, Texture2D textura_escada, Texture2D textura_porta); // desenhar o mapa com base na matriz do mapa

void desenhar_jogador(Vector2 pos, Texture2D textura, int frame, Direcao direcao);

void desenhar_inimigos(Inimigo inimigos[MAX_INIMIGOS], int n_inimigos, Texture2D textura_inimigo);

void desenhar_jogo(Jogo jogo, Texture2D textura_jogador, Texture2D fundoJogo, Texture2D textura_chao, Texture2D textura_inimigo, Texture2D textura_escada, Texture2D textura_porta);

void desenhar_menu(Ambiente *ambiente, Texture2D fundoMenu);

void desenhar_tela_perdeu(Ambiente * ambiente, Texture2D fundo);

void desenhar_tela_ganhou(Ambiente * ambiente, Texture2D fundo);

void desenhar_pausa (Ambiente *ambiente, Texture2D textura_jogador, Texture2D fundoJogo, Texture2D textura_chao, Texture2D textura_inimigo, Texture2D textura_escada, Texture2D textura_porta);

void desenhar_tela_nome(Ambiente * ambiente);

void desenhar_ranking(Ambiente *ambiente);

void desenhar_texto_centralizado(const char *texto, int y, int tamanho, Color cor, int com_sombra);

#endif