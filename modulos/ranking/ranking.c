#include "tipos/tipos.h"
#include "constantes/constantes.h"
#include <stdio.h>
#include <string.h>

/*Modulo para lidar com o ranking: 
- abrir arquivo do ranking
- organizar ordem do arquivo
- escrever novas informacoes no arquivo
- receber nome do jogador*/

int descarregar_arquivo(int *tam, Usuario output[MAX_USERS]) { // 1 = sucesso; 0 = erro
    FILE *arq;

    arq = fopen("ranking.bin", "a+b");
    if (arq == 0) {
        printf("ERRO: Arquivo nao encontrado.\n");
        return 0;
    }

    size_t lidos = fread(tam, sizeof(int), 1, arq); // le quantos usuarios estao cadastrados

    if (lidos != 1 || *tam < 0 || *tam > MAX_USERS) { // checa se o arquivo tem o tamanho certo
        printf("ERRO: Arquivo invalido.\n");
        fclose(arq);
        return 0;
    }

    // ler o arquivo e gaurdar em um vetor    
    fread(output, sizeof(Usuario), *tam, arq); // le os dados dos usuarios e guarda em usuarios
    fclose(arq);
    return 1;
}

void ordenar_ranking() {
    FILE *arq;
    int tam = 0;
    arq = fopen("ranking.bin", "r+b");
    if (arq == NULL) {
        printf("ERRO: Arquivo nao encontrado para ordenar.\n");
        return;
    }

    Usuario usuarios[MAX_USERS] = {0};
    descarregar_arquivo(&tam, usuarios);

    // utilizar insertion sort para ordenar
    for (int i = 1; i < tam; i++) {
        Usuario a = usuarios[i];
        int j = i - 1;

        /* Mover elementos de usuarios[0..i-1], que são
           maiores que a, para uma posição à frente da posição atual */
        while (j >= 0 && usuarios[j].pontos > a.pontos) {
            usuarios[j + 1] = usuarios[j];
            j = j - 1;
        }
        usuarios[j + 1] = a;
    }

    // escrever no arquivo a lista ordenada
    rewind(arq); // voltar ao inicio do arquivo paara escrever
    fwrite(&tam, sizeof(int), 1, arq);
    fwrite(usuarios, sizeof(Usuario), tam, arq);

    fclose(arq);
}

int adicionar_usuario(Usuario novo) {
    Usuario usuarios[MAX_USERS] = {0};
    int tam = 0;
    descarregar_arquivo(&tam, usuarios);

    // adicionar o usuario
    if (tam < MAX_PLACAR) {
        usuarios[tam] = novo;
        tam++;
    } else {
        usuarios[tam - 1] = novo;
    }

    FILE *arq;
    arq = fopen("ranking.bin", "r+b");
    if (arq == NULL) {
        printf("ERRO: Arquivo nao encontrado para escrita.\n");
        return 0;
    }
    rewind(arq);
    // escrever dados atualizados 
    fwrite(&tam, sizeof(int), 1, arq);
    fwrite(usuarios, sizeof(Usuario), tam, arq);
    fclose(arq);

    // ordenar o arquivo
    ordenar_ranking();
    return 1;
}

int nome_ja_existe(char nome[MAX_NOME]) { // checa se um dado nome ja existe na base de dados
    Usuario usuarios[MAX_USERS] = {0};
    int tam = 0;
    descarregar_arquivo(&tam, usuarios);

    for (int i = 0; i < tam; i++) {
        if (strcmp(nome, usuarios[i].nome) == 0) return 1;
    }
    return 0;
}

int pontuacao_minima(int pontuacao) { // checa se uma dada pontuação entra no ranking ou não
    Usuario usuarios[MAX_USERS] = {0};
    int tam = 0;
    descarregar_arquivo(&tam, usuarios);

    if (tam == 0 || tam < MAX_PLACAR) {
        return 1;
    }
    
    if (pontuacao > usuarios[tam-1].pontos) {
        printf("Sua pontuacao entrou no ranking!!\n");
        return 1;
    } else if (tam == 0) {
        return 1;
    }
    printf("Sua pontuacao nao entrou no ranking...\n");
    return 0;
}

void inicializar_ranking() {
    FILE *arq;
    int tam = 0;

    arq = fopen("ranking.bin", "a+b");
    if (arq == 0) {
        printf("ERRO: Arquivo nao encontrado.\n");
        return;
    }

    size_t lidos = fread(&tam, sizeof(int), 1, arq); // le quantos usuarios estao cadastrados

    if (lidos != 1 || tam <= 0 || tam > MAX_USERS) { // checa se o arquivo tem o tamanho certo
        printf("IMPORTANTE: ranking vazio.\n");
        fwrite(0, sizeof(int), 1, arq);
        fclose(arq);
        return;
    }
    ordenar_ranking();
}