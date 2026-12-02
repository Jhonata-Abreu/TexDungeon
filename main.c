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

        if(opt == 1){
            // Lógica para iniciar nova partida
            manterjogo = 1;
            NumItem = -1;
            preparar_console();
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

            while (fscanf(save, "%hd %hd %d %hd %hd %d %d %d %d %d", &pos.X, &pos.Y, &personagem.pontos, &personagem.posicao.X, &personagem.posicao.Y, &personagem.turno, &personagem.barravida, &personagem.bolsa.Pocao, &salaAtual, &NumItem) != EOF)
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
