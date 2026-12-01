#ifndef ANIMACOES_H
#define ANIMACOES_H

typedef struct Jogo Jogo;
typedef struct Jogador Jogador;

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

extern const DefinicaoAnimacao DEFINICOES_ANIMACAO[QTD_ANIMACOES]; 

void atualizar_animacao_jogador(Jogo *jogo);

void avancar_frame_animacao(Jogador *jogador);

#endif

