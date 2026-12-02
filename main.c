#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "interface.h"

jogador personagem;
COORD pos = {1, 1};
int salaAtual = 0;
int manterjogo, NumItem = -1, ganhar_perder = -1;

static void executar_partida(void)
{
    manterjogo = 1;
    ganhar_perder = -1;
    system("cls");

    while (manterjogo) {
        des_masmorra(&pos);
        Comandos comandos = ler_comandos();
        if (comandos.sair) {
            if (confirmar_save() && salvar_partida() != ARQUIVO_OK) {
                puts("Não foi possível salvar. A partida continua.");
                system("pause");
                system("cls");
                continue;
            }
            manterjogo = 0;
            return;
        }

        if (comandos.pocao) {
            mostrar_acao(usar_pocao());
        }
        if (comandos.inventario) {
            mostrar_inventario(&personagem.bolsa, NumItem + 1);
        }
        if (tentar_mover(&pos, comandos.dx, comandos.dy) && manterjogo) {
            Acao acao = resolver_casa(&pos);
            if (acao != NENHUMA_ACAO) {
                des_masmorra(&pos);
                mostrar_acao(acao);
            }
        }
        Sleep(100);
    }
}

static void iniciar_partida(void)
{
    pos = (COORD){1, 1};
    salaAtual = 0;
    NumItem = -1;
    personagem.posicao = pos;
    personagem.barravida = MAX_VIDA;
    personagem.pontos = 0;
    personagem.turno = 0;
    personagem.bolsa.Pocao = 0;
    inicializar_entidades();
}

static void consultar_ranking(void)
{
    int pontos[MAX_RANKING];
    size_t quantidade;
    EstadoArquivo estado = carregar_ranking(pontos, &quantidade);
    if (estado == ARQUIVO_OK || estado == ARQUIVO_AUSENTE) {
        mostrar_ranking(pontos, quantidade);
    } else if (estado == ARQUIVO_INVALIDO) {
        puts("O arquivo de histórico contém dados inválidos.");
    } else {
        puts("Não foi possível carregar o histórico.");
    }
    system("pause");
}

static void finalizar_partida(void)
{
    ResultadoPartida resultado = {
        .vitoria = ganhar_perder,
        .turnos = personagem.turno,
        .itens = NumItem + 1
    };
    resultado.pontos = calcular_pontuacao(resultado.itens, resultado.turnos, personagem.bolsa.Pocao);
    if (resultado.vitoria) {
        resultado.estrelas = calcular_estrelas(resultado.itens, resultado.turnos, resultado.pontos);
    }
    EstadoArquivo estado = registrar_resultado(&resultado);
    system("cls");
    mostrar_resultado(&resultado);
    if (estado != ARQUIVO_OK) {
        puts("Não foi possível registrar o resultado no histórico.");
    }
}

int main(void)
{
    preparar_console();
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
    memcpy(personagem.bolsa.item, nomesItens, sizeof nomesItens);

    while (ganhar_perder == -1) {
        int opcao = ler_opcao_menu();
        if (opcao == 1) {
            iniciar_partida();
            executar_partida();
        } else if (opcao == 2) {
            EstadoArquivo estado = carregar_partida();
            if (estado == ARQUIVO_OK) {
                executar_partida();
            } else {
                if (estado == ARQUIVO_AUSENTE) {
                    puts("Nenhum jogo salvo. Inicie uma nova partida pelo menu.");
                } else if (estado == ARQUIVO_INVALIDO) {
                    puts("O arquivo de save contém dados inválidos.");
                } else {
                    puts("Não foi possível carregar o jogo salvo.");
                }
                system("pause");
            }
        } else if (opcao == 3) {
            consultar_ranking();
        } else if (opcao == 4) {
            break;
        } else {
            puts("Opção inválida.");
            system("pause");
        }
    }

    if (ganhar_perder != -1) {
        finalizar_partida();
    }
    puts("Jogo encerrado.");
    return 0;
}
