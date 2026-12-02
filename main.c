#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"interface.h"
#include"entidades.h"
#include"jogo.h"

/*
    Comando para compilar no terminal(copiar e colar no terminal): gcc -std=c11 -Wall -Wextra -pedantic main.c interface.c entidades.c -o app.exe
    Comando para executar(copiar e colar no terminal): ./app.exe
*/

jogador personagem;
int manterjogo, NumItem = -1, ganhar_perder = -1;
int controleItem[MAX_SALAS][ALTURA][LARGURA];
int controleArmadilha[MAX_SALAS][ALTURA][LARGURA];
int controleVida[MAX_SALAS][ALTURA][LARGURA];

void verificacao(void)
{
    for (int sala = 0; sala < MAX_SALAS; sala++) {
        for (int linha = 0; linha < ALTURA; linha++) {
            for (int coluna = 0; coluna < LARGURA; coluna++) {
                char casa = salas[sala].mapa[linha][coluna];
                controleItem[sala][linha][coluna] = (casa == 'c');
                controleArmadilha[sala][linha][coluna] = (casa == 'A');
                controleVida[sala][linha][coluna] = (casa == 'v');
            }
        }
    }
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

        if (opt == 1) {
            NumItem = -1;
            verificacao();
            executar_partida(&pos);
        }

        if (opt == 2) {
            FILE *save = fopen("saves.txt", "r");
            if (save == NULL) {
                printf("erro ao abrir o save ou save inexistente\n");
                continue;
            }

            COORD posicao_salva;
            jogador jogador_salvo = personagem;
            int sala_salva, ultimo_item_salvo;
            int campos_lidos = fscanf(save, "%hd %hd %d %hd %hd %d %d %d %d %d",
                                     &posicao_salva.X, &posicao_salva.Y, &jogador_salvo.pontos,
                                     &jogador_salvo.posicao.X, &jogador_salvo.posicao.Y,
                                     &jogador_salvo.turno, &jogador_salvo.barravida,
                                     &jogador_salvo.bolsa.Pocao, &sala_salva, &ultimo_item_salvo);
            fclose(save);

            if (campos_lidos != 10 ||
                posicao_salva.X < 0 || posicao_salva.X >= LARGURA ||
                posicao_salva.Y < 0 || posicao_salva.Y >= ALTURA ||
                sala_salva < 0 || sala_salva >= MAX_SALAS ||
                ultimo_item_salvo < -1 || ultimo_item_salvo >= MAX_ITENS) {
                printf("Erro ao ler o save.\n");
                continue;
            }

            pos = posicao_salva;
            personagem = jogador_salvo;
            salaAtual = sala_salva;
            NumItem = ultimo_item_salvo;
            executar_partida(&pos);
        }

        // opção 3 do menu, mostra o ranking e o submenu
        if(opt == 3){
            mostrar_ranking(textRanking); // Chama a função mostrar_ranking com um parametro string
            system("pause");         
        }

        if (ganhar_perder == 0 || ganhar_perder == 1) {
            opt = 4;
        }
        
    }while(opt != 4);
    
    system("cls");
    int itens_coletados = NumItem + 1;
    personagem.pontos = calcular_pontuacao(itens_coletados, personagem.turno, personagem.bolsa.Pocao);
    
    if (ganhar_perder == 0) {
        printf("Você morreu, mais cuidado com as armadilhas\n");
        printf("Turnos jogados: %d\n", personagem.turno);
        printf("Itens coletados: %d\n", itens_coletados);
        printf("Pontos obtidos: %d", personagem.pontos);
        printf("\n\n");
    
    } else if (ganhar_perder == 1) {
        
        printf("Você chegou ao fim, meus parabens\n");
        printf("Turnos jogados: %d\n", personagem.turno);
        printf("Pontos obtidos: %d\n", personagem.pontos);
        printf("Itens coletados: %d\n", itens_coletados);

        int estrelas = calcular_estrelas(itens_coletados, personagem.turno, personagem.pontos);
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
