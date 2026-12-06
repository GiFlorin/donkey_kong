#include "animacoes.h"
#include "tipos/tipos.h"
#include "jogador/jogador.h"

const DefinicaoAnimacao DEFINICOES_ANIMACAO[QTD_ANIMACOES] = {

    [ANIM_PARADA] = {0, 1, 0.0f},

    [ANIM_ANDANDO] = {0, 2, 0.25f}, //Comeca no quadro 0, usa 3 quadros, troca de quadro a cada 0,12 segundos

    [ANIM_PULANDO] = {2, 1, 0.0f},

    [ANIM_SUBINDO_ESCADA] = {3, 2, 0.30f}

};
/*os quadros sao as imagens no png, a ordem é a seguinte:
0   1
2   3
4*/

void atualizar_animacao_jogador(Jogo *jogo) {

    Jogador *jogador = &jogo->jogador;

    int escada = jogador_esta_na_escada(jogador->pos, jogo->mapa);

    // Se estiver pulando
    if (jogador->vel_y != 0) {
        jogador->animacao = ANIM_PULANDO;
    }

    // Se estiver na escada
    else { 
        if (escada) {
            jogador->animacao = ANIM_SUBINDO_ESCADA;
        }

        // Se estiver andando horizontalmente
        else { 
            if (IsKeyDown(KEY_A) || IsKeyDown(KEY_D)) {
                jogador->animacao = ANIM_ANDANDO;
            }

            // Caso contrário, está parado
            else {
                jogador->animacao = ANIM_PARADA;
            }
        }
    }
}


void avancar_frame_animacao(Jogador *jogador) {

    DefinicaoAnimacao definicao =
        DEFINICOES_ANIMACAO[jogador->animacao];

    // Se a animação tiver apenas um quadro, não precisa trocar
    if (definicao.quantidade_frames <= 1) {
        jogador->frame_atual = definicao.primeiro_frame;
        jogador->tempo_animacao = 0;
        return;
    }

    // Conta o tempo
    jogador->tempo_animacao += GetFrameTime();

    // Verifica se chegou a hora de trocar o quadro
    if (jogador->tempo_animacao >= definicao.intervalo) {

        jogador->tempo_animacao = 0;

        jogador->frame_atual++;

        // Volta pro primeiro quadro quando chega  no último
        if (jogador->frame_atual >=
            definicao.primeiro_frame + definicao.quantidade_frames) {

            jogador->frame_atual = definicao.primeiro_frame;
        }
    }
}

