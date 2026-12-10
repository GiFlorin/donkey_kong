#include "ui.h"
#include <raylib.h>
#include "tipos/tipos.h"
#include "constantes/constantes.h"
#include "render/render.h"
#include "jogo/jogo.h"
#include "ranking/ranking.h"
#include <stdio.h>
#include <string.h>

void menu(Ambiente * ambiente) {
    typedef enum {
        COMECAR,
        RANKING,
        NIVEIS,
        SAIR
    } OPCAO_MENU;
    char tecla = (char)GetCharPressed();
    if (ambiente->estado_tela != TELA_MENU) {
        ambiente->estado_tela = TELA_MENU;
        ambiente->opc_selecionada = 0;
        printf("Entrando no menu\n");
    }
    else {
        if (tecla == 'w') {
            ambiente->opc_selecionada += 3;
        } else {
            if (tecla == 's')
                ambiente->opc_selecionada++;
        }
        if (IsKeyPressed(KEY_ENTER)) {
            switch(ambiente->opc_selecionada % 4) {
                case COMECAR: inicializar_jogo(ambiente); break;
                case RANKING: tela_ranking(ambiente); break;
                case NIVEIS: break;
                case SAIR: ambiente->estado_tela = TELA_SAIR;
                default: printf("ERRO: opcao menu invalida");
            }
        }
    }
}

void tela_perdeu(Ambiente * ambiente) {
    if (ambiente->estado_tela != TELA_PERDEU) {
        ambiente->estado_tela = TELA_PERDEU;
    }

    if (IsKeyPressed(KEY_SPACE)) { // vai para o menu ao apertar espaço
        menu(ambiente);
    }
}

void tela_ganhou(Ambiente * ambiente) {
    if (ambiente->estado_tela != TELA_GANHOU) { // muda o estado da tela quando entra na funcao
        ambiente->estado_tela = TELA_GANHOU;
        printf("VOCE GANHOU\n");
    }

    if (IsKeyPressed(KEY_SPACE)) { // vai para o menu ao apertar espaço
        if ((strlen(ambiente->user.nome) <= 2) && pontuacao_minima(ambiente->user.pontos)) { 
        // se o nome ainda não tiver sido preenchido e a pontuacao entrar no ranking
            tela_nome(ambiente); // vai para a tela do nome
        } else { 
            menu(ambiente);
        } 
    }
}

void pausa(Ambiente *ambiente) {
    if (IsKeyPressed(KEY_P)) {
        ambiente->estado_tela = TELA_JOGANDO;
    }

    if (IsKeyPressed(KEY_SPACE)) { // vai para o menu ao apertar espaço
    menu(ambiente);
    }
}

void tela_nome(Ambiente *ambiente) {
    if (ambiente->estado_tela != TELA_NOME) {
        ambiente->estado_tela = TELA_NOME;
        printf("Perguntando o nome\n");
    }

    Rectangle textBox = { LARGURA_JANELA/3.0f - 100, 350, 500, 60 };
    static int mouse_no_texto = 0;
    static int contador_letras = 0;
    static char nome[MAX_NOME] = {0};

    if (CheckCollisionPointRec(GetMousePosition(), textBox)) mouse_no_texto = 1;
    else mouse_no_texto = 0;

    if (IsKeyPressed(KEY_ENTER)) { // inicia o jogo ao apretar enter
        if (strlen(nome) <= 2) {printf("Nome deve ter no minimo 3 caracteres!!\n");}
        else { 
            if (nome_ja_existe(nome)) printf("Esse nome ja existe, tente outro!!\n");
            else { 
                adicionar_usuario(ambiente->user);
                menu(ambiente); 
                printf("NOME: %s\n", nome);
            }
        }
    }

    if (mouse_no_texto)
    {
        // Set the window's cursor to the I-Beam
        SetMouseCursor(MOUSE_CURSOR_IBEAM);

        // Get char pressed (unicode character) on the queue
        int key = GetCharPressed();

        // Check if more characters have been pressed on the same frame
        while (key > 0)
        {
            // NOTE: Only allow keys in range [32..125]
            if ((key >= 32) && (key <= 125) && (contador_letras < MAX_NOME))
            {
                nome[contador_letras] = (char)key;
                nome[contador_letras+1] = '\0'; // Add null terminator at the end of the string
                contador_letras++;
            }

            key = GetCharPressed();  // Check next character in the queue
        }

        if (IsKeyPressed(KEY_BACKSPACE))
        {
            contador_letras--;
            if (contador_letras < 0) contador_letras = 0;
            nome[contador_letras] = '\0';
        }
    }
    else SetMouseCursor(MOUSE_CURSOR_DEFAULT);

    strcpy(ambiente->user.nome, nome);
}

void tela_ranking(Ambiente *ambiente) {
    if (ambiente->estado_tela != TELA_RANKING) {
        ambiente->estado_tela = TELA_RANKING;
    }
    else {
        if (IsKeyPressed(KEY_ENTER)) { // vai para o menu ao apertar enter
        menu(ambiente);
        }
    }
}
