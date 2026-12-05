#include "tipos/tipos.h"
#include "constantes/constantes.h"

/*Modulo para lidar com o ranking: 
- abrir arquivo do ranking
- organizar ordem do arquivo
- escrever novas informacoes no arquivo
- receber nome do jogador*/
#include <stdio.h>

void ordenar_ranking() {
    FILE *arq;
    Usuario usuarios[MAX_USERS];
    int tam = 0;
    arq = fopen("ranking.bin", "r+b");
    if (arq == 0) {
        printf("ERRO: Arquivo nao encontrado.\n");
        return;
    }

    size_t lidos = fread(&tam, sizeof(int), 1, arq); // le quantos usuarios estao cadastrados

    if (lidos != 1 || tam < 0 || tam > MAX_USERS) { // checa se o arquivo tem o tamanho certo
        printf("ERRO: Arquivo invalido.\n");
        fclose(arq);
        return;
    }

    // ler o arquivo e gaurdar em um vetor    
    fread(usuarios, sizeof(Usuario), tam, arq); // le os dados dos usuarios e guarda em usuarios

    // utilizar insertion sort para ordenar
    for (int i = 1; i < tam; i++) {
        Usuario a = usuarios[i];
        int j = i - 1;

        /* Mover elementos de usuarios[0..i-1], que são
           maiores que a, para uma posição à frente da posição atual */
        while (j >= 0 && usuarios[j].pontos < a.pontos) {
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