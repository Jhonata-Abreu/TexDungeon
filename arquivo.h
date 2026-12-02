#ifndef ARQUIVO_H
#define ARQUIVO_H

#include <stddef.h>

#define MAX_RANKING 10

typedef enum {
    ARQUIVO_OK,
    ARQUIVO_AUSENTE,
    ARQUIVO_INVALIDO,
    ARQUIVO_ERRO
} EstadoArquivo; // enum que representa o estado do arquivo, indicando se a operação foi bem-sucedida, se o arquivo está ausente, se contém dados inválidos ou se ocorreu um erro durante a operação

typedef struct {
    int vitoria;
    int pontos;
    int turnos;
    int itens;
    int estrelas;
} ResultadoPartida; // struct que representa o resultado de uma partida, contendo informações sobre vitória, pontos, turnos, itens coletados e estrelas obtidas

EstadoArquivo salvar_partida(void); // Função que salva o estado atual da partida em um arquivo, retornando o estado do arquivo após a operação
EstadoArquivo carregar_partida(void); // Função que carrega o estado da partida a partir de um arquivo, retornando o estado do arquivo após a operação
EstadoArquivo registrar_resultado(const ResultadoPartida *resultado); // Função que registra o resultado de uma partida em um arquivo, retornando o estado do arquivo após a operação
EstadoArquivo carregar_ranking(int pontos[MAX_RANKING], size_t *quantidade); // Função que carrega o ranking de pontos a partir de um arquivo, preenchendo o array de pontos e retornando o estado do arquivo após a operação

#endif
