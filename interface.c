#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "interface.h"

char campo_visao[ALTURA][LARGURA + 1];

// Descarta o excedente de uma entrada longa para preservar a próxima leitura.
bool ler_linha(char texto[], int capacidade)
{
    if (!fgets(texto, capacidade, stdin)) {
        return false;
    }
    if (!strchr(texto, '\n') && !feof(stdin)) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        texto[0] = '\0';
    }
    return true;
}

// Função que exibe o menu principal do jogo, permitindo ao jogador iniciar uma nova partida, carregar um jogo salvo, consultar o ranking ou sair do jogo
int ler_opcao_menu(void)
{
    system("cls");
    printf("1-Iniciar nova partida\n");
    printf("2-Carregar jogo salvo\n");
    printf("3-Consultar ranking\n");
    printf("4-Sair do jogo\n");
    printf("Escolha: ");
    fflush(stdout);

    char entrada[64];
    if (!ler_linha(entrada, sizeof entrada)) {
        return 4;
    }
    char *fim;
    long opcao = strtol(entrada, &fim, 10);
    while (isspace((unsigned char)*fim)) {
        fim++;
    }
    return opcao >= 1 && opcao <= 4 && *fim == '\0' ? (int)opcao : 0;
}

// Função que lê os comandos do jogador, incluindo movimento, sair do jogo, usar poção e abrir inventário
Comandos ler_comandos(void)
{
    return (Comandos){
        .dx = !!(GetAsyncKeyState('D') & 0x8000) - !!(GetAsyncKeyState('A') & 0x8000),
        .dy = !!(GetAsyncKeyState('S') & 0x8000) - !!(GetAsyncKeyState('W') & 0x8000),
        .sair = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0,
        .pocao = (GetAsyncKeyState('F') & 0x8000) != 0,
        .inventario = (GetAsyncKeyState('M') & 0x8000) != 0
    };
}

// solicita ao jogador se deseja salvar o jogo, retornando verdadeiro se a resposta for afirmativa e falso caso contrário
bool confirmar_save(void)
{
    printf("Deseja salvar o jogo? [S/N] ");
    fflush(stdout); // Garante que a mensagem seja exibida antes da entrada do usuário

    char entrada[64];
    if (!ler_linha(entrada, sizeof entrada)) {
        return false;
    }
    const char *resposta = entrada;
    while (isspace((unsigned char)*resposta)) {
        resposta++;
    }
    return *resposta == 's' || *resposta == 'S';
}

// mostra os itens coletados pelo jogador, incluindo o número de poções e os nomes dos itens, com base na quantidade fornecida
void mostrar_inventario(const inventario *bolsa, int quantidade)
{
    system("cls");
    printf("INVENTÁRIO\n\n");
    if (quantidade == 0) {
        puts("Nenhum item coletado.");
    }
    for (int i = 0; i < quantidade; i++) {
        printf("Num %d: %s\n", i + 1, bolsa->item[i]);
    }
    system("pause");
    system("cls");
}

// mostra o ranking de pontos obtidos pelos jogadores
void mostrar_ranking(const int pontos[], size_t quantidade)
{
    puts("\n=====Ranking======\n");
    if (quantidade == 0) {
        puts("Nenhuma partida registrada.");
        return;
    }
    for (size_t i = 0; i < quantidade; i++) {
        printf("%d\n", pontos[i]);
    }
}

// mostra o resultado final da partida, incluindo vitória ou derrota, turnos jogados, itens coletados, pontos obtidos e estrelas obtidas
void mostrar_resultado(const ResultadoPartida *resultado)
{
    puts(resultado->vitoria ? "Você chegou ao fim, parabéns!" :
                              "Você morreu. Cuidado com as armadilhas.");
    printf("Turnos jogados: %d\nItens coletados: %d\nPontos obtidos: %d\n",
           resultado->turnos, resultado->itens, resultado->pontos);

    if (resultado->vitoria) {
        printf("Estrelas obtidas: %d\n", resultado->estrelas);
        if (resultado->estrelas == 0) {
            puts("☆ ☆ ☆");
        }
        for (int i = 0; i < resultado->estrelas; i++) {
            printf("★ ");
        }
        puts("");
    }
}

// Função que verifica se há linha de visão entre o personagem e um alvo
bool linhaVisao(const COORD *posicao, int alvoX, int alvoY){
    int x = posicao->X;
    int y = posicao->Y;
    
    int dx = abs(alvoX - x);
    int dy = abs(alvoY - y);
    int sx = (alvoX > x) ? 1 : -1;
    int sy = (alvoY > y) ? 1 : -1;
    int err = dx - dy;

    while(true){
        if(x == alvoX && y == alvoY){
            break; // chegou ao alvo
        }
        if(salas[salaAtual].mapa[y][x] == '#'){
            return false; // linha de visão obstruída por uma parede
        }
        // Calcula o erro e ajusta a posição
        int e2 = err * 2;
        // Ajusta a posição x se necessário
        if(e2 > -dy){
            err -= dy;
            x += sx;
        }
        // Ajusta a posição y se necessário
        if(e2 < dx){
            err += dx;
            y += sy;
        }

    }
    return true; // linha de visão desobstruída
}

// Função para atualizar o campo de visão
void atualizarVisao(const COORD *posicao){
    for(int i = 0; i < ALTURA; i++){
        for(int j = 0; j < LARGURA; j++){
            // Lógica para atualizar o campo de visão
            int dx = j - posicao->X;
            int dy = i - posicao->Y;

            bool raioVisao = (dx * dx + dy * dy) <= 16; // raio de visão de 4 unidades
            if(raioVisao && linhaVisao(posicao, j, i))
            {
                campo_visao[i][j] = 1; // visível
            } else {
                campo_visao[i][j] = 0; // não visível
            }
        }
    }
}

// Função para desenhar a masmorra no console, mostrando o personagem e os elementos visíveis
void des_masmorra(const COORD *posicao)
{
    HANDLE saida = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(saida, (COORD){0, 0});
    atualizarVisao(posicao);

    for (int linha = 0; linha < ALTURA; linha++) {
        for (int coluna = 0; coluna < LARGURA; coluna++) {
            char casa = salas[salaAtual].mapa[linha][coluna];
            if (!campo_visao[linha][coluna]) {
                printf(" ");
            } else if (linha == posicao->Y && coluna == posicao->X) {
                printf("☭");
            } else if (casa == 'c') {
                printf("■");
            } else if (casa == 'v') {
                printf("♥");
            } else if (casa == 'A' && controleArmadilha[salaAtual][linha][coluna] == 1) {
                printf(".");
            } else {
                printf("%c", casa);
            }
        }
        printf("\n");
    }

    printf("Turno: %d\nINFOS:\nVida: ", personagem.turno);
    for (int i = 0; i < personagem.barravida; i++) {
        printf("■ ");
    }
    printf("\nPoções: %d\n", personagem.bolsa.Pocao);
    puts("\nM: Inventário || ESC: Sair\n\nMover: W, A, S, D || F: Usar poção");
    fflush(stdout);
}

// Função para mostrar a ação realizada pelo jogador, com base no tipo de ação
void mostrar_acao(Acao acao)
{
    switch (acao) {
        case ITEM_COLETADO:
            printf("Você achou um/uma %s\n", personagem.bolsa.item[NumItem]); // Mostra o item coletado
            break;
        case ITEM_JA_COLETADO:
            puts("Esse item já foi pego.");
            break;
        case INVENTARIO_CHEIO:
            puts("O inventário está cheio.");
            break;
        case POCAO_COLETADA:
            puts("Você pegou uma poção.");
            break;
        case POCAO_JA_COLETADA:
            puts("Essa poção já foi pega.");
            break;
        case ARMADILHA_ATIVADA:
            puts("Você caiu em uma armadilha, levou 2 de dano e ela se desfez.");
            break;
        case VIDA_CHEIA:
            puts("Sua vida está cheia.");
            return;
        case SEM_POCOES:
            puts("Você não tem poções.");
            return;
        case POCAO_USADA:
        case NENHUMA_ACAO:
            return;
    }
    system("pause");
    system("cls");
}

// Função para preparar o console, definindo a codificação e ocultando o cursor
void preparar_console(void)
{
    SetConsoleOutputCP(65001);
    HANDLE saida = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorinfo;
    if (GetConsoleCursorInfo(saida, &cursorinfo)) {
        cursorinfo.bVisible = FALSE;
        SetConsoleCursorInfo(saida, &cursorinfo);
    }
}
