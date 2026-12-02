#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "entidades.h"
#include "arquivo.h"

const char arquivo_save[] = "saves.txt";
const char arquivo_historico[] = "historico.txt";

// Função que determina o estado do arquivo com base no valor de errno após uma tentativa de abertura
EstadoArquivo estado_abertura(void)
{
    return errno == ENOENT ? ARQUIVO_AUSENTE : ARQUIVO_ERRO; // Se o arquivo não existe, retorna ARQUIVO_AUSENTE, caso contrário, retorna ARQUIVO_ERRO
}

// Lê um inteiro por vez, com limite de tamanho antes da conversão.
EstadoArquivo ler_inteiro(FILE *arquivo, int *valor)
{
    char texto[32];
    int lidos = fscanf(arquivo, " %31[0123456789+-]", texto); // lê um inteiro como string, ignorando espaços em branco
    if (lidos != 1) {
        if (ferror(arquivo)) { // verifica se ocorreu um erro de leitura
            return ARQUIVO_ERRO;
        }
        return lidos == EOF ? ARQUIVO_AUSENTE : ARQUIVO_INVALIDO;
    }

    int separador = fgetc(arquivo);
    if (ferror(arquivo)) {
        return ARQUIVO_ERRO;
    }

    char *fim;
    errno = 0;
    long numero = strtol(texto, &fim, 10);
    if (errno == ERANGE || fim == texto || *fim != '\0' ||
        numero < INT_MIN || numero > INT_MAX ||
        (separador != EOF && !isspace(separador))) {
        return ARQUIVO_INVALIDO;
    }

    *valor = (int)numero;
    return ARQUIVO_OK;
}

// Função que lê uma quantidade específica de campos inteiros de um arquivo, armazenando-os em um array
bool ler_campos(FILE *arquivo, int campos[], size_t quantidade)
{
    for (size_t i = 0; i < quantidade; i++) {
        if (ler_inteiro(arquivo, &campos[i]) != ARQUIVO_OK) { // Lê cada campo inteiro do arquivo e armazena no array campos
            return false;
        }
    }
    return true;
}

// Função que fecha o arquivo e retorna o estado do arquivo com base na validade dos dados lidos
EstadoArquivo fechar_leitura(FILE *arquivo, bool valido)
{
    bool falhou = ferror(arquivo);
    if (fclose(arquivo) != 0 || falhou) {
        return ARQUIVO_ERRO;
    }
    return valido ? ARQUIVO_OK : ARQUIVO_INVALIDO; // Retorna ARQUIVO_OK se os dados lidos forem válidos, caso contrário, retorna ARQUIVO_INVALIDO
}

// Função que retorna um ponteiro para o controle da casa com base na sala, linha e coluna fornecidas
int *controle_da_casa(int sala, int linha, int coluna)
{
    switch (salas[sala].mapa[linha][coluna]) {
        case 'c': return &controleItem[sala][linha][coluna];
        case 'v': return &controleVida[sala][linha][coluna];
        case 'A': return &controleArmadilha[sala][linha][coluna];
        default: return NULL;
    }
}

// Função que grava o estado atual do jogo em um arquivo, incluindo a posição do jogador, pontos, vida, poções, sala atual e itens coletados
bool gravar_save(FILE *arquivo)
{
    if (fprintf(arquivo, "%d %d %d %d %d %d %d %d %d %d\n",
                pos.X, pos.Y, personagem.pontos, personagem.posicao.X,
                personagem.posicao.Y, personagem.turno, personagem.barravida,
                personagem.bolsa.Pocao, salaAtual, NumItem) < 0) {
        return false;
    }

    // O marcador final permite detectar uma lista de entidades truncada.
    for (int sala = 0; sala < MAX_SALAS; sala++) {
        for (int linha = 0; linha < ALTURA; linha++) {
            for (int coluna = 0; coluna < LARGURA; coluna++) {
                int *controle = controle_da_casa(sala, linha, coluna);
                if (controle && *controle == 2 &&
                    fprintf(arquivo, "%d %d %d\n", sala, linha, coluna) < 0) {
                    return false;
                }
            }
        }
    }
    return fprintf(arquivo, "-1\n") >= 0;
}

// Função que salva o estado atual do jogo em um arquivo, criando um arquivo temporário antes de substituir o arquivo de save existente
EstadoArquivo salvar_partida(void)
{
    // Grava em um arquivo na mesma pasta antes de substituir o save anterior.
    char temporario[MAX_PATH];
    if (!GetTempFileNameA(".", "tex", 0, temporario)) {
        return ARQUIVO_ERRO;
    }

    FILE *arquivo = fopen(temporario, "w");
    bool gravado = false;
    if (arquivo) {
        gravado = gravar_save(arquivo);
        if (fclose(arquivo) != 0) {
            gravado = false;
        }
    }

    if (gravado && MoveFileExA(temporario, arquivo_save, MOVEFILE_REPLACE_EXISTING)) {
        return ARQUIVO_OK;
    }
    remove(temporario);
    return ARQUIVO_ERRO;
}

// Função que verifica se o arquivo de save existe e está acessível, retornando o estado do arquivo
bool ler_entidades(FILE *arquivo, bool consumidas[MAX_SALAS][ALTURA][LARGURA])
{
    int sala;
    EstadoArquivo leitura = ler_inteiro(arquivo, &sala);
    if (leitura == ARQUIVO_AUSENTE) {
        return true; // O formato antigo contém apenas o cabeçalho.
    }

    while (leitura == ARQUIVO_OK && sala != -1) {
        int casa[2];
        if (!ler_campos(arquivo, casa, 2)) {
            return false;
        }

        int linha = casa[0], coluna = casa[1];
        if (sala < 0 || sala >= MAX_SALAS || linha < 0 || linha >= ALTURA ||
            coluna < 0 || coluna >= LARGURA || !controle_da_casa(sala, linha, coluna) ||
            consumidas[sala][linha][coluna]) {
            return false;
        }
        consumidas[sala][linha][coluna] = true;
        leitura = ler_inteiro(arquivo, &sala);
    }
    return leitura == ARQUIVO_OK && ler_inteiro(arquivo, &sala) == ARQUIVO_AUSENTE;
}

// Função que carrega o estado do jogo a partir de um arquivo, restaurando a posição do jogador, pontos, vida, poções, sala atual e itens coletados
EstadoArquivo carregar_partida(void)
{
    FILE *arquivo = fopen(arquivo_save, "r");
    if (!arquivo) {
        return estado_abertura();
    }

    enum { X, Y, PONTOS, X_JOGADOR, Y_JOGADOR, TURNOS, VIDA, POCOES, SALA, ITEM, TOTAL };
    int campos[TOTAL];
    bool consumidas[MAX_SALAS][ALTURA][LARGURA] = {0};
    bool valido = ler_campos(arquivo, campos, TOTAL) &&
                  campos[X] >= 0 && campos[X] < LARGURA &&
                  campos[Y] >= 0 && campos[Y] < ALTURA &&
                  campos[X_JOGADOR] >= 0 && campos[X_JOGADOR] < LARGURA &&
                  campos[Y_JOGADOR] >= 0 && campos[Y_JOGADOR] < ALTURA &&
                  campos[SALA] >= 0 && campos[SALA] < MAX_SALAS &&
                  campos[ITEM] >= -1 && campos[ITEM] < MAX_ITENS &&
                  campos[TURNOS] >= 0 &&
                  campos[VIDA] >= 1 && campos[VIDA] <= MAX_VIDA &&
                  campos[POCOES] >= 0 && campos[POCOES] <= MAX_SALAS * ALTURA * LARGURA &&
                  salas[campos[SALA]].mapa[campos[Y]][campos[X]] != '#' &&
                  ler_entidades(arquivo, consumidas);

    EstadoArquivo estado = fechar_leitura(arquivo, valido);
    if (estado != ARQUIVO_OK) {
        return estado;
    }

    pos = (COORD){campos[X], campos[Y]}; // Restaura a posição do jogador
    personagem.posicao = (COORD){campos[X_JOGADOR], campos[Y_JOGADOR]};
    personagem.pontos = campos[PONTOS];
    personagem.turno = campos[TURNOS];
    personagem.barravida = campos[VIDA];
    personagem.bolsa.Pocao = campos[POCOES];
    salaAtual = campos[SALA];
    NumItem = campos[ITEM];

    inicializar_entidades(); // Inicializa os controles de itens, armadilhas e poções para cada sala
    for (int sala = 0; sala < MAX_SALAS; sala++) {
        for (int linha = 0; linha < ALTURA; linha++) {
            for (int coluna = 0; coluna < LARGURA; coluna++) {
                if (consumidas[sala][linha][coluna]) {
                    *controle_da_casa(sala, linha, coluna) = 2;
                }
            }
        }
    }
    return ARQUIVO_OK;
}

// Função que registra o resultado de uma partida no arquivo de histórico, incluindo vitória, pontos, turnos, itens coletados e estrelas obtidas
EstadoArquivo registrar_resultado(const ResultadoPartida *resultado)
{
    FILE *arquivo = fopen(arquivo_historico, "a");
    if (!arquivo) {
        return ARQUIVO_ERRO;
    }
    int gravado = fprintf(arquivo, "%d %d %d %d %d\n", resultado->vitoria, resultado->pontos,
                         resultado->turnos, resultado->itens, resultado->estrelas);
    int fechado = fclose(arquivo);
    return gravado >= 0 && fechado == 0 ? ARQUIVO_OK : ARQUIVO_ERRO;
}

// carrega o ranking do arquivo de histórico, armazenando os pontos em um array e a quantidade de entradas válidas
EstadoArquivo carregar_ranking(int pontos[MAX_RANKING], size_t *quantidade)
{
    *quantidade = 0;
    FILE *arquivo = fopen(arquivo_historico, "r");
    if (!arquivo) {
        return estado_abertura();
    }

    EstadoArquivo estado;
    int vitoria;
    while ((estado = ler_inteiro(arquivo, &vitoria)) == ARQUIVO_OK) {
        enum { PONTOS, TURNOS, ITENS, ESTRELAS, TOTAL };
        int campos[TOTAL];
        if (!ler_campos(arquivo, campos, TOTAL) ||
            (vitoria != 0 && vitoria != 1) || campos[TURNOS] < 0 ||
            campos[ITENS] < 0 || campos[ITENS] > MAX_ITENS ||
            campos[ESTRELAS] < 0 || campos[ESTRELAS] > 3) { // Verifica se os campos lidos são válidos
            estado = ARQUIVO_INVALIDO;
            break;
        }

        size_t posicao = 0;
        while (posicao < *quantidade && pontos[posicao] >= campos[PONTOS]) {
            posicao++;
        }
        if (posicao == MAX_RANKING) {
            continue;
        }

        if (*quantidade < MAX_RANKING) {
            (*quantidade)++;
        }
        for (size_t i = *quantidade - 1; i > posicao; i--) {
            pontos[i] = pontos[i - 1];
        }
        pontos[posicao] = campos[PONTOS];
    }

    estado = fechar_leitura(arquivo, estado == ARQUIVO_AUSENTE);
    if (estado == ARQUIVO_OK) {
        return ARQUIVO_OK;
    }
    *quantidade = 0;
    return estado;
}
