#include<stdio.h>
#include<stdlib.h>
#include <windows.h>
#include <stdbool.h>
#include"entidades.h"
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

void salvarRanking(void){
    printf("\nDigite seu nome para salvar no ranking: ");
    char nome[20];
    scanf("%19s", nome);
    FILE *arqRanking = fopen("ranking.txt", "a");
    if(arqRanking == NULL){
        printf("Erro ao abrir o arquivo de ranking\n");
        return;
    }
    fprintf(arqRanking, "Nome: %s | Pontos: %d | Itens coletados: %d | Turnos jogados: %d\n", nome, personagem.pontos, (NumItem + 1), personagem.turno);
    fclose(arqRanking);
}

void mostrar_ranking(){
    FILE *arqRanking = fopen("ranking.txt", "r");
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
void des_masmorra(char mapa[ALTURA][LARGURA], COORD *pos)
{
    SetConsoleOutputCP(65001);// Configura a saída do console do windows para interpretar UTF-8
    
    int i, j, jaRealizado;// Variávei de controle do loop e de evento
    HANDLE hsaid = GetStdHandle(STD_OUTPUT_HANDLE);//variável especial que lida com o output do sistema
    COORD coord = {0, 0};// Variável que coloca a coordenada para o canto superior esquerdo
    SetConsoleCursorPosition(hsaid,coord);//Move o cursor para canto superior esquerdo do console

    atualizarVisao(); // Atualiza o campo de visão antes de desenhar a masmorra
    printf("\nM: Menu. Pressione ESC para sair.\n"); 
    printf("\nMover:  W, A, S,D .F : Poções.\n");
    printf("\n");
    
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
                printf("@");

                //Se o player estiver em uma armadilha
                if (armadilhas[salaAtual][i][j] == 1 && controleArmadilha[salaAtual][i][j] == 1) {
                    controleArmadilha[salaAtual][i][j] = 2;
                    personagem.barravida -= 2;
                    jaRealizado = 3;  

                }

                //Se estiver em uma poção
                if (localvida[salaAtual][i][j] == 1 && controleVida[salaAtual][i][j] == 1) {
                    controleVida[salaAtual][i][j] = 2;
                    personagem.bolsa.Pocao += 1;

                } else if (controleVida[salaAtual][i][j] == 2) {
                    jaRealizado = 2;
                }

                //Se estiver em um item
                if (itens[salaAtual][i][j] == 1 && controleItem[salaAtual][i][j] == 1) {
                    controleItem[salaAtual][i][j] = 2;
                    NumItem++;
                    Ctrl = 1;
                    
                } else if (controleItem[salaAtual][i][j] == 2) {
                    jaRealizado = 1;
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
    fflush(stdout);
    //Caso a pessoa já tenha passado pelo ponto de poção, armadilha ou item
    if (jaRealizado == 1) {
        if (Ctrl == 1)
        {
            printf("Você achou um/uma %s\n", personagem.bolsa.item[NumItem]);
            Sleep(1500);
            Ctrl = 0;
            system("pause"); 
            system("cls");
                    
        } else { 
            printf("Esse item já foi pego.\n\n");
            Sleep(100);
            system("pause"); //Para não ficar piscando sem parar
            system("cls"); //Para limpar a mesnagem apos a pessoa sair de cima do item/poção/armadilha
        
        }
    } else if (jaRealizado == 2) {
        printf("Essa poção já foi pega.\n\n");
        Sleep(100);
        system("pause");
        system("cls");

    } else if (jaRealizado == 3) {
        printf("Você caiu caiu em uma armadilha, levou 2 de dano e ela se desfez \n\n");
        Sleep(1000);
        system("pause");
        system("cls");

    } 
    
    //printf("\nUse as teclas W, A, S e D para se movimentar.Pressione F para usar poções. Pressione ESC para sair.\n");
    
}

// Função para ocultar o cursor do console
void ocultar_cur()
{
    HANDLE hsaida = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorinfo;
    GetConsoleCursorInfo(hsaida, &cursorinfo);
    cursorinfo.bVisible = FALSE;
    SetConsoleCursorInfo(hsaida, &cursorinfo);
}
