#ifndef TIPOS_H
#define TIPOS_H

#include "constantes/constantes.h"
#include <raylib.h>

// ENUMS
typedef enum {
    TELA_MENU, 
    TELA_JOGANDO, 
    TELA_NIVEIS,
    TELA_PAUSA,
    TELA_RANKING, 
    TELA_PERDEU,
    TELA_GANHOU, 
    TELA_NOME, 
    TELA_SAIR
} EstadoTela;

//qual animacao o jogador esta fazendo
typedef enum {
    ANIM_PARADA,
    ANIM_ANDANDO,
    ANIM_PULANDO,
    ANIM_SUBINDO_ESCADA,
    QTD_ANIMACOES
} AnimacaoJogador;

//caracteristicas da animacao
typedef struct {
    int primeiro_frame; //indide do primeiro quadro utilizado
    int quantidade_frames; //quantidade de quadros da animacao
    float intervalo; //tempo de trocas de quadro em segundos
} DefinicaoAnimacao;


typedef enum { ESQUERDA = -1, DIREITA = 1 } Direcao;

// STRUCTS
typedef struct Jogador { // struct jogador
    Vector2 pos;          // posiçao no raylib é ancorada no ponto superior esquerdo
    float   vel_y;        // velocidade vertical do jogador
    int     ativo;        // 1 = vivo, 0 = morto

    AnimacaoJogador animacao; //animacao atual
    int frame_atual; //guarda o quadro que esta sendo exibido
    float tempo_animacao;
    Direcao direcao; //guarda se esta olhando para esquerdao ou direita
} Jogador;

typedef struct {
    Vector2 pos;         // posicao
    int dir;             // direcao que ele esta andando atualmente
    int vivo;            // se ele esta vivo ou nao
} Inimigo;

typedef struct Jogo {
    char mapa[MAPA_LINHAS][MAPA_COLUNAS];  // matriz do mapa
    Inimigo inimigos[MAX_INIMIGOS];        // vetor com todos os inimigos do mapa
    int n_inimigos;                        // numero de inimigos no mapa
    float tempo;                           // cronometro do nivel
    Jogador jogador;                       // dados do jogador
    char caminho_fase[MAX_CAMINHO];        // caminho arquivo mapa fase
    int fase_num;

} Jogo;

typedef struct {
    char nome[MAX_NOME];
    float tempo;
    int pontos;
} Usuario;

typedef struct {
    Jogo jogo;
    int estado_tela;
    Usuario user;
    int opc_selecionada;     // opcao selecionada atual nos menus do jogo
} Ambiente;



#endif