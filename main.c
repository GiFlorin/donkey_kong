#include <raylib.h>
#include <stdio.h>

// modulos locais
#include "mapa/mapa.h"
#include "constantes/constantes.h"
#include "render/render.h"
#include "tipos/tipos.h"
#include "jogo/jogo.h"
#include "ui/ui.h"
#include "ranking/ranking.h"
#include <string.h>
#include <stdio.h>

int main(void)
{
    // DECLARACAO VARIAVEIS DO JOGO
    Ambiente ambiente = {0};
    ambiente.estado_tela = TELA_MENU;
    strcpy(ambiente.jogo.caminho_fase, "mapas/mapa1.txt");
    
    // inicializar tela
    InitWindow(LARGURA_JANELA, ALTURA_JANELA, "Donkey Kong");
    SetTargetFPS(FPS_ALVO);
    inicializar_ranking();

     // carregar imagens
    Texture2D textura_jogador = LoadTexture("assets/menina.png");
    Texture2D fundoMenu = LoadTexture("assets/menu.png");
    Texture2D fundoVencerPerder = LoadTexture("assets/vencerperder.png");
    Texture2D fundoJogo = LoadTexture("assets/fundodojogo.png");
    Texture2D textura_chao = LoadTexture("assets/chao.png");
    Texture2D textura_inimigo = LoadTexture("assets/inimigo.png");
    Texture2D textura_escada = LoadTexture("assets/escada.png");

    Image img_porta = LoadImage("assets/porta.png");
    ImageResize(&img_porta, TAMANHO_BLOCO, TAMANHO_BLOCO);
    Texture2D textura_porta = LoadTextureFromImage(img_porta);

    InitAudioDevice();
    Music musica = LoadMusicStream("assets/natal.wav");
    SetMusicVolume(musica, 0.5f); 
    PlayMusicStream(musica);

    // MAQUINA DE ESTADOS DO JOGO
    while (!WindowShouldClose() && ambiente.estado_tela != TELA_SAIR)
    {
        UpdateMusicStream(musica); //musica roda todo frame
        switch (ambiente.estado_tela) {
            case TELA_MENU:    menu(&ambiente); break;

            case TELA_NIVEIS:  printf("TELA LISTA DE NIVEIS\n"); break;
            
            case TELA_JOGANDO: atualizar_jogo(&ambiente); break;

            case TELA_PAUSA:   pausa(&ambiente); break;

            case TELA_PERDEU:  tela_perdeu(&ambiente); break;
            
            case TELA_GANHOU:  tela_ganhou(&ambiente); break;

            case TELA_NOME:    tela_nome(&ambiente); break;

            case TELA_RANKING: tela_ranking(&ambiente); break;

            case TELA_SAIR:    printf("TELA SAINDO...\n"); break;

            default:           printf("ERRO: Estado de tela inválido\n"); break;
        }
        // DESENHAR
        BeginDrawing();
        switch (ambiente.estado_tela) {
            case TELA_MENU:    desenhar_menu(&ambiente, fundoMenu); break;

            case TELA_NIVEIS:  printf("TELA LISTA DE NIVEIS\n"); break;
            
            case TELA_JOGANDO: desenhar_jogo(ambiente.jogo, textura_jogador, fundoJogo, textura_chao, textura_inimigo, textura_escada,textura_porta); break;

            case TELA_PAUSA:   desenhar_pausa(&ambiente, textura_jogador, fundoJogo, textura_chao, textura_inimigo, textura_escada, textura_porta); break;

            case TELA_PERDEU:  desenhar_tela_perdeu(&ambiente, fundoVencerPerder); break;
            
            case TELA_GANHOU:  desenhar_tela_ganhou(&ambiente, fundoVencerPerder); break;

            case TELA_NOME:    desenhar_tela_nome(&ambiente); break;

            case TELA_RANKING: desenhar_ranking(&ambiente); break;

            case TELA_SAIR:    printf("TELA SAINDO...\n"); break;

            default:           printf("ERRO: Estado de tela inválido\n"); break;
        
        }
        EndDrawing();
    }
    
    UnloadTexture(textura_jogador);
    UnloadTexture(fundoMenu);
    UnloadTexture(fundoVencerPerder);
    UnloadTexture(fundoJogo);
    UnloadTexture(textura_chao);
    UnloadTexture(textura_inimigo);
    UnloadTexture(textura_escada);
    UnloadTexture(textura_porta);

    UnloadMusicStream(musica);
    CloseAudioDevice();

    CloseWindow();
    return 0;
}
