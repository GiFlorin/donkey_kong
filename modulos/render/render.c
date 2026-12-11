#include <stdio.h>
#include <raylib.h>
#include "tipos/tipos.h"
#include "constantes/constantes.h"
#include "ranking/ranking.h"
#include <string.h>


void desenhar_mapa(char map[MAPA_LINHAS][MAPA_COLUNAS], Texture2D textura_chao, Texture2D textura_escada, Texture2D textura_porta) { // desenhar o mapa com base na matriz do mapa
    int lin = MAPA_LINHAS;
    int col = MAPA_COLUNAS;
    int w = GetScreenWidth();
    int h = GetScreenHeight();

    for(int l = 0; l < lin; l++) {
        for(int c = 0; c < col; c++) {
            int x0 = c * w / col;
            int y0 = l * h / lin;

            int x1 = (c + 1) * w / col;
            int y1 = (l + 1) * h / lin;

            if (map[l][c] == PLATAFORMAS) // chao
                DrawTextureEx(textura_chao, (Vector2){x0, y0}, 0.0f, 1.0f, WHITE);

            else if (map[l][c] == ESCADA || map[l][c] == SUBIDA_ESCADA){ // escada

                // escada no meio de uma plataforma: desenha o chao por baixo
                if (map[l][c] == ESCADA && ((c > 0 && map[l][c-1] == PLATAFORMAS) || (c < MAPA_COLUNAS - 1 && map[l][c+1] == PLATAFORMAS))) //evitando ler fora do mapa
                    DrawTexture(textura_chao, c * TAMANHO_BLOCO, l * TAMANHO_BLOCO, WHITE);

                DrawTexture(textura_escada, c * TAMANHO_BLOCO, l * TAMANHO_BLOCO, WHITE);
            }

            else if(map[l][c] == PORTA) // porta
                DrawTexture(textura_porta, c * TAMANHO_BLOCO, l * TAMANHO_BLOCO, WHITE);
        }
    }
}

/*frame = 0: primeira linha, primeira coluna.
frame = 1: primeira linha, segunda coluna.
frame = 2: segunda linha, primeira coluna.
frame = 3: segunda linha, segunda coluna.
frame = 4: terceira linha, primeira coluna.*/

void desenhar_jogador(Vector2 pos, Texture2D textura, int frame, Direcao direcao) { //frame é qual desenho queremos, textura é a imagem original da menina 
   Rectangle origem = { //a regiao que queremos recortar da imagem original
    (frame % 2) * 32, //x
    (frame / 2) * 32, //y
    32, //largura
    32 // altura
};

    // Posição e tamanho onde queremos desenhar na tela
    Rectangle destino = {
        pos.x,
        pos.y,
        32,
        32
    };

    if (direcao == DIREITA) { //muda a direcao da personagem
    origem.x += 32;
    origem.width = -32;
    }

    DrawTexturePro(textura, origem, destino,
               (Vector2){0, 0}, 0, WHITE);
}

void desenhar_inimigos(Inimigo inimigos[MAX_INIMIGOS], int n_inimigos, Texture2D textura_inimigo) {
    for (int i = 0; i < n_inimigos; i++) {
        if (inimigos[i].vivo == 1) {

            float largura = textura_inimigo.width;

            if (inimigos[i].dir == DIREITA)
                largura = -largura; //largura é criada de novo a cada volta do for, um inimigo não afeta o outro.

            Rectangle origem = {0, 0, largura, textura_inimigo.height};
            DrawTextureRec(textura_inimigo, origem, inimigos[i].pos, WHITE);
        }
    }
}

void desenhar_hud(int fase_num, float tempo) {
    char str_fase[100], str_tempo[100];

    sprintf(str_fase, "%d", fase_num);
    sprintf(str_tempo, "%.1f", tempo);

    DrawText(str_fase, TAM_FONTE, 10, TAM_FONTE, WHITE);       // Draw text (using default font)
    DrawText(str_tempo, LARGURA_JANELA - (TAM_FONTE * 3), 10, TAM_FONTE, WHITE); 
}

void desenhar_jogo(Jogo jogo, Texture2D textura_jogador, Texture2D fundoJogo, Texture2D textura_chao, Texture2D textura_inimigo, Texture2D textura_escada, Texture2D textura_porta) {

    DrawTexturePro(
    fundoJogo,
    (Rectangle){0, 0, fundoJogo.width, fundoJogo.height},
    (Rectangle){0, 0, GetScreenWidth(), GetScreenHeight()},
    (Vector2){0, 0},
    0.0f,
    WHITE
    );

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.7f)); // camada escurinha

    desenhar_mapa(jogo.mapa, textura_chao, textura_escada, textura_porta);
    desenhar_inimigos(jogo.inimigos, jogo.n_inimigos, textura_inimigo);
    desenhar_jogador(jogo.jogador.pos,     textura_jogador,
    jogo.jogador.frame_atual, 
    jogo.jogador.direcao
);
    desenhar_hud(jogo.fase_num, jogo.tempo);
}

void desenhar_texto_centralizado(const char *texto, int y, int tamanho, Color cor, int com_sombra) {
    int x = (GetScreenWidth() - MeasureText(texto, tamanho)) / 2;
    if (com_sombra) {
        DrawText(texto, x - 3, y - 3, tamanho, BLACK);
    }
    DrawText(texto, x, y, tamanho, cor);
}

void desenhar_menu(Ambiente *ambiente, Texture2D fundoMenu) {
    
    char opcoes[3][20] = {"COMECAR", "RANKING", "SAIR"};
    int opc_atual = ambiente->opc_selecionada % 3;

    DrawTexturePro(
        fundoMenu,
        (Rectangle){0, 0, fundoMenu.width, fundoMenu.height},
        (Rectangle){0, 0, LARGURA_JANELA, ALTURA_JANELA}, // onde a imagem sera desenhada
        (Vector2){0, 0},
        0.0f,
        WHITE
    );

    int tam_subtitulo = TAM_FONTE - 5;
    int y = GetScreenHeight() / 3 + 100; // ponto inicial vertical
    int passo = 35;                      // espaçamento uniforme entre linhas

    desenhar_texto_centralizado("THE SALVATION", GetScreenHeight() / 5 - 60, 40, WHITE, 0);
    desenhar_texto_centralizado("OF CHRISTMAS",  GetScreenHeight() / 5 - 15, 40, WHITE, 0);

    // Escrita com negrito
    desenhar_texto_centralizado("O Papai Noel está entalado em uma chaminé", y,             tam_subtitulo, RED,    1);
    desenhar_texto_centralizado("Os filhos do Grinch querem deixá-lo lá.",  y + passo,     tam_subtitulo, GREEN,  1);
    desenhar_texto_centralizado("Suba as escadas, fuja deles e...",         y + passo * 2, tam_subtitulo, YELLOW, 1);
    desenhar_texto_centralizado("SALVE O NATAL!",                           y + passo * 3, tam_subtitulo, RED,    1);

    // OPCOES DO MENU
    for (int i = 0; i < 3; i++) {
        Color cor = BLACK;
        if (opc_atual == i) cor = RAYWHITE;
        DrawText(opcoes[i], GetScreenWidth()/2 - 100, GetScreenHeight()/5 + 400 + 50 * i, TAM_FONTE, cor); 
    }
}

void desenhar_tela_perdeu(Ambiente * ambiente, Texture2D fundo) {
    char texto[50] = {0};
    sprintf(texto, "Tempo de jogo: %.1f", ambiente->jogo.tempo);

   DrawTextureEx(fundo, (Vector2){0, 0}, 0.0f, (float)GetScreenWidth() / fundo.width, WHITE);

    DrawText("VOCE PERDEU :(", GetScreenWidth()/4, GetScreenHeight()/5 +10 , 60, WHITE); 
    DrawText(texto, GetScreenWidth()/4*2.3, GetScreenHeight()/4*2.85, TAM_FONTE, WHITE); 
    DrawText("SPACE \npara voltar ao jogo", GetScreenWidth()/4*2.3, GetScreenHeight()/4 * 2.1, TAM_FONTE, WHITE); 
    
}

void desenhar_tela_ganhou(Ambiente * ambiente, Texture2D fundo) {
    char texto[50] = {0};
    sprintf(texto, "Tempo de jogo: %.1f", ambiente->jogo.tempo);

    DrawTextureEx(fundo, (Vector2){0, 0}, 0.0f, (float)GetScreenWidth() / fundo.width, WHITE);

    DrawText("VOCE GANHOU!!!", GetScreenWidth()/4, GetScreenHeight()/5+10, 60, WHITE); 
    DrawText(texto, GetScreenWidth()/4*2.3, GetScreenHeight()/4*2.85, TAM_FONTE, WHITE); 
    DrawText("SPACE \npara voltar ao menu", GetScreenWidth()/4*2.3, GetScreenHeight()/4 * 2.1, TAM_FONTE, WHITE); 
    
}

void desenhar_pausa (Ambiente *ambiente, Texture2D textura_jogador, Texture2D fundoJogo, Texture2D textura_chao, Texture2D textura_inimigo, Texture2D textura_escada, Texture2D textura_porta){
    //o jogo parado, como fundo
    desenhar_jogo(ambiente->jogo, textura_jogador, fundoJogo, textura_chao, textura_inimigo, textura_escada, textura_porta);

    //tamanho da caixa
    int largura_caixa = LARGURA_JANELA * 0.6;
    int altura_caixa  = ALTURA_JANELA * 0.4; 
    //caixa no centro:
    int x_caixa = (LARGURA_JANELA - largura_caixa) / 2;
    int y_caixa = (ALTURA_JANELA - altura_caixa) / 2;

    //fundo escuro na caixa
    DrawRectangle(x_caixa, y_caixa, largura_caixa, altura_caixa, Fade(RED, 0.9f));

    char titulo[] = "PAUSADO";
    char dica[]   = "Aperte P para continuar";
    char dica_espaco[] = "SPACE para voltar ao menu";

    int x_titulo = x_caixa + (largura_caixa - MeasureText(titulo, TAM_FONTE*2)) / 2;
    int x_dica   = x_caixa + (largura_caixa - MeasureText(dica, TAM_FONTE)) / 2;
    int x_dica_espaco = x_caixa + (largura_caixa - MeasureText(dica_espaco, TAM_FONTE))   / 2;


    DrawText(titulo, x_titulo, y_caixa + altura_caixa / 4,     TAM_FONTE*2, BLACK);
    DrawText(dica,   x_dica,   y_caixa + altura_caixa * 2 / 3, TAM_FONTE,   BLACK);
    DrawText(dica_espaco, x_dica_espaco, y_caixa + altura_caixa * 0.80f, TAM_FONTE,   BLACK);

}

void desenhar_tela_nome(Ambiente *ambiente) {
    ClearBackground(DARKGREEN);
    char nome[MAX_NOME] = {0};
    strcpy(nome, ambiente->user.nome);
    Rectangle textBox = { LARGURA_JANELA/3.0f - 100, 350, 500, 60 };
    static int contador_letras = 0;
    static int mouse_no_texto = 0;
    static int contador_frames = 0;

    if (CheckCollisionPointRec(GetMousePosition(), textBox)) mouse_no_texto = 1;
    else mouse_no_texto = 0;

    DrawText("Digite o seu nome!", 300, 200, TAM_FONTE, RAYWHITE);

    DrawRectangleRec(textBox, LIGHTGRAY);
    if (mouse_no_texto) DrawRectangleLines((int)textBox.x, (int)textBox.y, (int)textBox.width, (int)textBox.height, RED);
    else DrawRectangleLines((int)textBox.x, (int)textBox.y, (int)textBox.width, (int)textBox.height, DARKGRAY);

    DrawText(nome, (int)textBox.x + 5, (int)textBox.y + 8, 40, MAROON);

    DrawText(TextFormat("Aperte ENTER para continuar!"), 315, 500, 20, RAYWHITE);

    if (mouse_no_texto)
    {
        if (contador_letras < MAX_NOME-1)
        {
            // Draw blinking underscore char
            if (((contador_frames/20)%2) == 0) DrawText("_", (int)textBox.x + 8 + MeasureText(nome, 40), (int)textBox.y + 12, 40, MAROON);
        }
        else DrawText("Tamanho máximo do nome atingido...", 230, 300, 20, GRAY);
    }

    if (mouse_no_texto) contador_frames++;
    else contador_frames = 0;
}

void desenhar_ranking(Ambiente *ambiente) {
    int tam = 0;
    Usuario usuarios[MAX_PLACAR] = {0};
    descarregar_arquivo(&tam, usuarios);
    ClearBackground(ORANGE);

    DrawText("RANKING", LARGURA_JANELA/4, 50, 40, RAYWHITE); // titulo

    Rectangle caixa = { LARGURA_JANELA/7, 150, LARGURA_JANELA/4 * 3, ALTURA_JANELA/3 *2};
    DrawRectangleRec(caixa, LIGHTGRAY);
    DrawRectangleLines((int)caixa.x, (int)caixa.y, (int)caixa.width, (int)caixa.height, RED);

    for(int i = 0; i < tam; i++) {
        int y = (caixa.y + 20) + 60 * i;

        char pos[5] = {0};
        char pontos[10] = {0};
        Color cor = MAROON;

        if (strcmp(ambiente->user.nome, usuarios[i].nome) == 0) {
            cor = BLUE;
        }

        snprintf(pos, sizeof(pos), "%d", i+1);
        snprintf(pontos, sizeof(pontos), "%d", usuarios[i].pontos);
        // printf("String: %s\n", texto);

        DrawText(pos, caixa.x + 20, y, 40, cor); // posicao
        DrawText(usuarios[i].nome, caixa.x + (caixa.width/2) - 70, y, 40, cor); // nome
        DrawText(pontos, caixa.x + caixa.width - 60, y, 40, cor); // pontuacao
        DrawText("Aperte ENTER para continuar", LARGURA_JANELA/2-60, ALTURA_JANELA-20, 40, RAYWHITE);
    }
}
