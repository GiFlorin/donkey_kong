#include <stdio.h>
#include <string.h>
#include "jogo.h"
#include "tipos/tipos.h"
#include "jogador/jogador.h"
#include "inimigo/inimigo.h"
#include "mapa/mapa.h"
#include "ui/ui.h"
#include <raylib.h>
#include "jogador/animacoes.h"

void inicializar_jogo(Ambiente * ambiente) {
    if (ambiente->estado_tela != TELA_JOGANDO) {
        ambiente->estado_tela = TELA_JOGANDO;
        printf("Entrando no jogo\n");
        // Carregar nivel
        ambiente->jogo.tempo = 0;
        ambiente->jogo.fase_num = 1;
        strcpy(ambiente->jogo.caminho_fase, "mapas/mapa1.txt");
        carregar_nivel(&ambiente->jogo);
    }
}

void atualizar_jogo(Ambiente * ambiente) {
     Jogo *jogo = &ambiente->jogo;

    //pausar o jogo ao apertar P
    if (IsKeyPressed(KEY_P)) {
    ambiente->estado_tela = TELA_PAUSA;
    return;
}
    //  atualiza a contagem de tempo
    jogo->tempo += GetFrameTime(); // get frame time = o tempo (em s) desde o ultimo frame
    jogador_atualizar_pos_y(jogo);
    movimento_inimigos(jogo->mapa, jogo->inimigos, jogo->n_inimigos);


    // checar se o jogador esta colidindo com o inimigo
    if (inimigo_colide_jogador(jogo->jogador.pos, jogo->inimigos, jogo->n_inimigos)) {
        printf("MORREU\n");
        tela_perdeu(ambiente);
        return; //jogo para pois ocorreu a colisao
    }

    //se o jogador tocou na porta (devolve 1), ele ganhou
    if (jogador_tocou_na_porta(jogo->jogador.pos, jogo->mapa)){
        if (jogo->fase_num == 1) {
            jogo->fase_num = 2;
            strcpy(jogo->caminho_fase, "mapas/mapa2.txt");
            carregar_nivel(jogo);
            return;
        }

        ambiente->user.tempo = ambiente->jogo.tempo;
        ambiente->user.pontos = (int)ambiente->user.tempo;
        ambiente->estado_tela = TELA_GANHOU;
        return; // para tudo se o jogo ganhar, nao move mais ninguem
    }
        
    // Input mover personagem
    if (IsKeyDown(KEY_A)) {
         jogo->jogador.direcao = ESQUERDA;
        mover_jogador(-1, &jogo->jogador);
    }

    else if (IsKeyDown(KEY_D)) {
        jogo->jogador.direcao = DIREITA;
        mover_jogador(1, &jogo->jogador);
    }

    // Input pular
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_SPACE)) {
        movimento_escada(1, &(jogo->jogador.pos), jogador_esta_na_escada(jogo->jogador.pos, jogo->mapa), jogo->mapa);
        if (!jogador_esta_na_escada(jogo->jogador.pos, jogo->mapa) || (jogador_esta_na_escada(jogo->jogador.pos, jogo->mapa) == 2)) // TODO consertar isso
            jogador_pula(jogo);
        
    }
    else if (IsKeyDown(KEY_S)) 
        movimento_escada(-1, &(jogo->jogador.pos), jogador_esta_na_escada(jogo->jogador.pos, jogo->mapa), jogo->mapa);

    // Atualiza a animação do jogador
    atualizar_animacao_jogador(jogo);

    // Avança os quadros da animação
    avancar_frame_animacao(&jogo->jogador);
    
}
