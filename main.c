#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"interface.h"
#include"entidades.h"
#include"jogo.h"
//-Wall -Wextra -pedantic
/*
    Comando para compilar no terminal(copiar e colar no terminal): gcc -std=c11  main.c interface.c entidades.c -o app.exe
    Comando para executar(copiar e colar no terminal): ./app.exe
*/

jogador personagem;
int manterjogo, NumItem = -1, ganhar_perder = -1;
int itens[MAX_SALAS][30][50], armadilhas[MAX_SALAS][30][50], localvida[MAX_SALAS][30][50];
int controleItem[MAX_SALAS][30][50], controleArmadilha[MAX_SALAS][30][50], controleVida[MAX_SALAS][30][50];

typedef struct {
    int sala;
    int linha;
    int coluna;
} PosicaoSala;

static void marcarPosicoes(int mapa[][ALTURA][LARGURA],
                           int controle[][ALTURA][LARGURA],
                           const PosicaoSala posicoes[], size_t quantidade)
{
    for (size_t i = 0; i < quantidade; i++) {
        PosicaoSala posicao = posicoes[i];
        mapa[posicao.sala][posicao.linha][posicao.coluna] = 1;
        controle[posicao.sala][posicao.linha][posicao.coluna] = 1;
    }
}

void verificacao(void)
{
    static const PosicaoSala posicoesArmadilhas[] = {
        // Sala 1
        {0, 25, 27},
        {0, 25, 26},
        {0, 19, 27},
        {0, 19, 26},
        {0, 22, 1},
        {0, 7, 7},
        {0, 12, 34},
        {0, 14, 14},
        {0, 23, 42},
        {0, 7, 46},
        {0, 27, 16},
        {0, 15, 3},

    //Itens
    controleItem[1][1][25] = 1;
    controleItem[1][5][7] = 1;
    controleItem[1][11][5] = 1;
    controleItem[1][12][25] = 1;
    controleItem[1][16][25] = 1;
    controleItem[1][28][9] = 1;
    
    //////////////////////////////////////////////////SALA 3
    //Armadilhas
    controleArmadilha[2][4][38] = 1;
    controleArmadilha[2][5][37] = 1;
    controleArmadilha[2][5][38] = 1;
    controleArmadilha[2][7][7] = 1;
    controleArmadilha[2][7][10] = 1;
    controleArmadilha[2][9][6] = 1;
    controleArmadilha[2][12][41] = 1;
    controleArmadilha[2][15][3] = 1;
    controleArmadilha[2][18][25] = 1;
    controleArmadilha[2][23][17] = 1;
    controleArmadilha[2][23][18] = 1;
    controleArmadilha[2][23][31] = 1;
    controleArmadilha[2][23][34] = 1;
    controleArmadilha[2][27][47] = 1;

        // Sala 3
        {2, 4, 38},
        {2, 5, 37},
        {2, 5, 38},
        {2, 7, 7},
        {2, 7, 10},
        {2, 9, 6},
        {2, 12, 41},
        {2, 15, 3},
        {2, 18, 25},
        {2, 23, 17},
        {2, 23, 18},
        {2, 23, 31},
        {2, 23, 34},
        {2, 27, 47},

    //Itens
    controleItem[2][1][1] = 1;
    controleItem[2][4][45] = 1;
    controleItem[2][12][25] = 1;
    controleItem[2][19][25] = 1;
    controleItem[2][21][13] = 1;
    controleItem[2][28][48] = 1;
    
    //////////////////////////////////////////////////SALA 4
    //Armadilhas
    controleArmadilha[3][2][25] = 1;
    controleArmadilha[3][9][10] = 1;
    controleArmadilha[3][9][12] = 1;
    controleArmadilha[3][9][37] = 1;
    controleArmadilha[3][9][39] = 1;
    controleArmadilha[3][14][2] = 1;
    controleArmadilha[3][14][21] = 1;
    controleArmadilha[3][14][22] = 1;
    controleArmadilha[3][19][20] = 1;
    controleArmadilha[3][22][12] = 1;
    controleArmadilha[3][24][5] = 1;
    controleArmadilha[3][28][23] = 1;
    controleArmadilha[3][28][25] = 1;
    controleArmadilha[3][28][46] = 1;

    static const PosicaoSala posicoesItens[] = {
        // Sala 1
        {0, 5, 22},
        {0, 4, 41},
        {0, 8, 22},
        {0, 11, 34},
        {0, 20, 5},
        {0, 28, 1},
        {0, 28, 48},

    //Itens
    controleItem[3][1][1] = 1;
    controleItem[3][5][26] = 1;
    controleItem[3][9][4] = 1;
    controleItem[3][16][19] = 1;
    controleItem[3][19][23] = 1;
    controleItem[3][28][24] = 1;

        // Sala 3
        {2, 1, 1},
        {2, 4, 45},
        {2, 12, 25},
        {2, 19, 25},
        {2, 21, 13},
        {2, 28, 48},

        // Sala 4
        {3, 1, 1},
        {3, 5, 26},
        {3, 9, 4},
        {3, 16, 19},
        {3, 19, 23},
        {3, 28, 24},
    };

    marcarPosicoes(armadilhas, controleArmadilha, posicoesArmadilhas,
                   sizeof posicoesArmadilhas / sizeof posicoesArmadilhas[0]);
    marcarPosicoes(localvida, controleVida, posicoesPocoes,
                   sizeof posicoesPocoes / sizeof posicoesPocoes[0]);
    marcarPosicoes(itens, controleItem, posicoesItens,
                   sizeof posicoesItens / sizeof posicoesItens[0]);
}

int main()
{
    
    SetConsoleOutputCP(65001); //Permite colocar os simbolos na matriz
    static const char nomesItens[][sizeof personagem.bolsa.item[0]] = {
        "Tocha", "Espada", "Capa", "Garfo", "Cajado", "Tampa de garrafa",
        "Pipa feita em 04/07/1791", "Bola", "Macaco hidraulico",
        "Desodorante de braço esquerdo", "Repimboca da parafuseta", "Omnitrix",
        "Cubo magico", "GTA IV", "Um Mecanimal de miniatura", "Livro do Stainbrunch",
        "Bicicleta do Moises", "Amolador de facas feitas aos Domingos", "PC de Fortnite",
        "Escudo de Ankh", "Gume do infinito", "Mousepad da pixau", "Lapiseira de caneta",
        "Chapéu do Seu Madruga", "Ponta de lança que eu fiz no Far Cry Primal"
    };
    _Static_assert(sizeof nomesItens == sizeof personagem.bolsa.item,
                   "A lista de nomes deve preencher o inventario");
    
    //Inicializa o jogador
    personagem.barravida = 7;
    personagem.turno = 0;
    personagem.pontos = 0;
    personagem.bolsa.Pocao = 0;
    memcpy(personagem.bolsa.item, nomesItens, sizeof nomesItens);
    

    int opt;
    char textRanking[50];
    
     // loop para menu de navegação
    do{
        mostrar_menu();
       
        
        if(scanf("%d", &opt) != 1 || opt > 4 || opt < 1){

            while(getchar() != '\n');
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
            continue;
        }

        if(opt == 1){
            // Lógica para iniciar nova partida
            manterjogo = 1;
            ocultar_cur();
            verificacao();
            system("cls");
            while (manterjogo)
            {
                ////////////////////////////////////////////////////////////////////////////////////
                des_masmorra(&pos);
                mov(&pos);
                Sleep(100);
                ////////////////////////////////////////////////////////////////////////////////////
            }
        }
        //opção 2 do menu, recarrega o jogo salvo
        if (opt == 2)
        {
            FILE* save;
            save = fopen("saves.txt", "r");
            if (save == NULL)
            {
                printf("erro ao abrir o save ou save inexistente\n");

            }

            while (fscanf(save, "%d %d %d %d %d %d %d %d %d", &pos.X, &pos.Y, &personagem.pontos, &personagem.posicao, &personagem.turno, &personagem.barravida, &personagem.bolsa.Pocao, &salaAtual, &NumItem) != EOF)
            {
                manterjogo = 1;
                preparar_console();
                system("cls");
                while (manterjogo)
                {
                    ////////////////////////////////////////////////////////////////////////////////////
                    des_masmorra(&pos);
                    mov(&pos);
                    Sleep(100);
                    ////////////////////////////////////////////////////////////////////////////////////
                }
            }
            
            fclose(save);
            
        }
        
        // opção 3 do menu, mostra o ranking e o submenu
        if(opt == 3){
            mostrar_ranking(textRanking); // Chama a função mostrar_ranking com um parametro string
            if(scanf("%d", &opt) != 1){
                while(getchar() != '\n');
                printf("opcao invalida\n");
                }            
        }

        if (ganhar_perder == 0 || ganhar_perder == 1) {
            opt = 4;
        }
        
    }while(opt != 4);
    
    system("cls");
    personagem.pontos = (( ((NumItem + 1) * 40) - (personagem.turno/5) ) + (personagem.bolsa.Pocao * 20));
    int pontos;
    
    if (ganhar_perder == 0) {
        printf("Você morreu, mais cuidado com as armadilhas\n");
        printf("Turnos jogados: %d\n", personagem.turno);
        printf("Itens coletados: %d\n", (NumItem + 1));
        printf("Pontos obtidos: %d", personagem.pontos);
        printf("\n\n");
    
    } else if (ganhar_perder == 1) {
        
        int estrelas = 0;
        printf("Você chegou ao fim, meus parabens\n");
        printf("Turnos jogados: %d\n", personagem.turno);
        printf("Pontos obtidos: %d\n", personagem.pontos);
        printf("Itens coletados: %d\n", (NumItem + 1));

        //Condições para ganhar estrelas
        if ((NumItem + 1) >= 13) {
            estrelas++;
        }
        
        if (personagem.turno <= 2700) {
            estrelas++;
        }
        
        if (personagem.pontos >= 460) {
            //Se a pessoa pegar os 25 itens, ela fica com 1000 pontos, se chegar no fim antes dos 2700 turnos, consegue a ultima estrela. Pois precisa de 460 
            //Talvez alguns itens a menos, já que cada poção vale 20 pontos( Itens valem 40)
            estrelas++;
        }
        
        printf("\nEstrelas obtidas: %d\n ", estrelas);
        if (estrelas == 0) {
            printf("☆ ☆ ☆");
            printf("\n\n");
        } else {
            for (int i = 0; i < estrelas; i++) {
                printf("★ ");
            }
            printf("\n\n");
        }
        
    }
    
    printf("Jogo encerrado.\n");

    return 0;
}
