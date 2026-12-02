#include<stdio.h>
#include<stdlib.h>
#include <windows.h>
#include <stdbool.h>
#include"entidades.h"
#include "interface.h"
#include"jogo.h"

COORD pos = {1, 1}; // Inicializa a posição do personagem no início da masmorra;
char campo_visao[ALTURA][LARGURA + 1];
int salaAtual = 0;
void mostrar_menu(void){
    system("cls");
    printf("1-Iniciar nova partida\n");
    printf("2-Carregar jogo salvo\n");
    printf("3-Mostrar ranking\n");
    printf("4-Sair do jogo\n");
    printf("Escolha: ");
}

void mostrar_subMenu(void){
    printf("\n========================\n");
    printf("1-Voltar ao menu\n");
    printf("========================\n");
}

void mostrar_ranking(const char *txtRanking){
    FILE *arqRanking = fopen(txtRanking, "r");
    // valida se o arquivo foi aberto corretamente
    if(arqRanking == NULL){
        printf("Erro ao abrir o arquivo ou arquivo inexistente\n");
        return;
    }
    // lê e exibe o conteúdo do arquivo de ranking
    char linha[20]; // buffer para armazenar cada linha do arquivo
    printf("\n========Ranking========\n");
    while(fgets(linha, sizeof(linha), arqRanking) != NULL){
        printf("%s", linha);
    }

    fclose(arqRanking);
}

// Função que verifica se há linha de visão entre o personagem e um alvo
bool linhaVisao(int alvoX, int alvoY){
    int x = pos.X;
    int y = pos.Y;
    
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
void atualizarVisao(){
    for(int i = 0; i < ALTURA; i++){
        for(int j = 0; j < LARGURA; j++){
            // Lógica para atualizar o campo de visão
            int dx = j - pos.X;
            int dy = i - pos.Y;

            bool raioVisao = (dx * dx + dy * dy) <= 16; // raio de visão de 4 unidades
            if(raioVisao && linhaVisao(j, i)) 
            {
                campo_visao[i][j] = 1; // visível
            } else {
                campo_visao[i][j] = 0; // não visível
            }
        }
    }
}

// Função para trocar de sala
void trocarSala(int *salaAtual, COORD *pos) {
    // verifica se não está na última sala
    if(salas[*salaAtual].mapa[pos->Y][pos->X] == '>' && *salaAtual < (MAX_SALAS - 1)){
        (*salaAtual)++;
        pos->X = 1;
    }
    // verifica se não está na primeira sala 
    else if(salas[*salaAtual].mapa[pos->Y][pos->X] == '<' && *salaAtual > 0){
        (*salaAtual)--;
        pos->X = LARGURA - 2;
    }
}

// Função para desenhar a masmorra
void des_masmorra(char mapa[ALTURA][LARGURA + 1], COORD *pos)
{
    SetConsoleOutputCP(65001);
    
    int i, j;
    enum {
        NENHUMA_ACAO,
        ITEM_COLETADO,
        ITEM_JA_COLETADO,
        INVENTARIO_CHEIO,
        POCAO_COLETADA,
        POCAO_JA_COLETADA,
        ARMADILHA_ATIVADA
    } acao = NENHUMA_ACAO;
    HANDLE hsaid = GetStdHandle(STD_OUTPUT_HANDLE);//variável especial que lida com o output do sistema
    COORD coord = {0, 0};
    SetConsoleCursorPosition(hsaid,coord);//Coloca a saida do console no canto superior esquerdo do console

    atualizarVisao(); // Atualiza o campo de visão antes de desenhar a masmorra

    for(i = 0; i < ALTURA; i++ )
    {
        for(j = 0; j < LARGURA; j++)
        {
            if(campo_visao[i][j] == 0){
                    printf(" ");
            }
            else if (i == pos->Y && j == pos->X)
            {
                //Opções de personagem ⛄ ⚓ ⛴ ⛑ ♿ ♞ ♜ ♛ ♚ ☭ ☎ ☢ ☣ ☻
                printf("☭");

                //Se o player estiver em uma armadilha
                if (armadilhas[salaAtual][i][j] == 1 && controleArmadilha[salaAtual][i][j] == 1) {
                    controleArmadilha[salaAtual][i][j] = 2;
                    personagem.barravida -= 2;
                    acao = ARMADILHA_ATIVADA;

                }

                //Se estiver em uma poção
                if (localvida[salaAtual][i][j] == 1 && controleVida[salaAtual][i][j] == 1) {
                    controleVida[salaAtual][i][j] = 2;
                    personagem.bolsa.Pocao += 1;
                    acao = POCAO_COLETADA;

                } else if (controleVida[salaAtual][i][j] == 2) {
                    acao = POCAO_JA_COLETADA;
                }

                //Se estiver em um item
                if (itens[salaAtual][i][j] == 1 && controleItem[salaAtual][i][j] == 1) {
                    if (NumItem < MAX_ITENS - 1) {
                        controleItem[salaAtual][i][j] = 2;
                        NumItem++;
                        acao = ITEM_COLETADO;
                    } else {
                        acao = INVENTARIO_CHEIO;
                    }
                } else if (controleItem[salaAtual][i][j] == 2) {
                    acao = ITEM_JA_COLETADO;
                }


            }
            else
            {
                if (salas[salaAtual].mapa[i][j] == 'c') {
                    printf("■");
                    continue;
                }
                
                if (salas[salaAtual].mapa[i][j] == 'v') {
                    printf("♥");
                    continue;
                }

                if (salas[salaAtual].mapa[i][j] == 'A' && controleArmadilha[salaAtual][i][j] == 1) {
                    printf(".");
                    continue;
                }
                
                printf("%c", salas[salaAtual].mapa[i][j]);
            }
            
        }
        printf("\n");
    }
    printf("Turno: %d\n", personagem.turno);
    printf("INFOS:\n");
    printf("Vida: ");
    
    for (int i = 0; i < personagem.barravida; i++) {
        printf("■ ");
    }

    printf("\nPoções: %d\n", personagem.bolsa.Pocao);

    printf("\nM: Menu Pressione ESC para sair.\n"); 
    printf("\nMover:  W, A, S,D .F : Poções.\n");
    fflush(stdout);
    switch (acao) {
        case ITEM_COLETADO:
            printf("Você achou um/uma %s\n", personagem.bolsa.item[NumItem]);
            Sleep(1500);
            break;
        case ITEM_JA_COLETADO:
            printf("Esse item já foi pego.\n\n");
            Sleep(100);
            break;
        case INVENTARIO_CHEIO:
            printf("O inventário está cheio.\n\n");
            break;
        case POCAO_COLETADA:
            printf("Você pegou uma poção.\n\n");
            break;
        case POCAO_JA_COLETADA:
            printf("Essa poção já foi pega.\n\n");
            Sleep(100);
            break;
        case ARMADILHA_ATIVADA:
            printf("Você caiu em uma armadilha, levou 2 de dano e ela se desfez.\n\n");
            Sleep(1000);
            break;
        case NENHUMA_ACAO:
            break;
    }

    if (acao != NENHUMA_ACAO) {
        system("pause");
        system("cls");
    }
}

static void ajustar_tamanho_console(HANDLE saida)
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (!GetConsoleScreenBufferInfo(saida, &info)) {
        return;
    }

    COORD atual = {
        info.srWindow.Right - info.srWindow.Left + 1,
        info.srWindow.Bottom - info.srWindow.Top + 1
    };
    COORD limite = GetLargestConsoleWindowSize(saida);
    COORD tamanho = {80, ALTURA + 10};
    tamanho.X = tamanho.X < limite.X ? tamanho.X : limite.X;
    tamanho.Y = tamanho.Y < limite.Y ? tamanho.Y : limite.Y;
    tamanho.X = tamanho.X > atual.X ? tamanho.X : atual.X;
    tamanho.Y = tamanho.Y > atual.Y ? tamanho.Y : atual.Y;
    if (tamanho.X == atual.X && tamanho.Y == atual.Y) {
        return;
    }

    COORD buffer = {
        tamanho.X > info.dwSize.X ? tamanho.X : info.dwSize.X,
        tamanho.Y > info.dwSize.Y ? tamanho.Y : info.dwSize.Y
    };
    // A janela só pode ocupar uma área que já exista no buffer do console.
    if ((buffer.X != info.dwSize.X || buffer.Y != info.dwSize.Y) &&
        !SetConsoleScreenBufferSize(saida, buffer)) {
        return;
    }

    SMALL_RECT janela = {0, 0, tamanho.X - 1, tamanho.Y - 1};
    SetConsoleWindowInfo(saida, TRUE, &janela);
}

void preparar_console(void)
{
    HANDLE saida = GetStdHandle(STD_OUTPUT_HANDLE);
    ajustar_tamanho_console(saida);

    CONSOLE_CURSOR_INFO cursorinfo;
    if (GetConsoleCursorInfo(saida, &cursorinfo)) {
        cursorinfo.bVisible = FALSE;
        SetConsoleCursorInfo(saida, &cursorinfo);
    }
}
