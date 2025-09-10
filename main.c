#include <stdlib.h>
#include <stdio.h>
#include <locale.h>
#include <time.h>
#include <string.h>

#define TAM_PLACA 9
#define SETORES 8
#define VAGAS 10

// definindo função para limpar a tela do usuário de forma portátil
void limparTela() {
  #ifdef _WIN32
    system("cls"); // Windows
  #else 
    system("clear"); // Linux / macOS
  #endif
}

struct VAGA {
  char placa[TAM_PLACA];
  time_t entrada;
};

int main() {
  struct VAGA todasVagas[SETORES][VAGAS];
  setlocale(LC_ALL, "Portuguese");

  int s, v, tempo = 0; 
  int op, i, j, pi, pj;
  float valorPagar, valorHora;
  char busca[TAM_PLACA], verificandoPlaca[TAM_PLACA];

  // Inicializa todas as vagas como livres
  for(i = 0; i < SETORES; i++) {
    for(j = 0; j < VAGAS; j++) {
      // "string copy" | strcpy(src, dest) , isto é, origem de source e destino de dest
      strcpy(todasVagas[i][j].placa, "-");
    }
  }

  printf("Digite o valor da hora: ");
  scanf("%f", &valorHora);

  do {
    limparTela();

    printf("\n");

    printf(
      "----Menu de Funções:----\n"
      "1- Estacionar carro na vaga\n"
      "2- Retirar carro da vaga\n"
      "3- Sair do sistema\n"
    );
    scanf("%d", &op);
    printf("\n");

    switch(op) {
      case 1:
        printf("Digite o número do setor (0 a %d): ", SETORES -1);
        scanf("%d", &s);
        
        printf("Digite o número da vaga (0 a %d): ", VAGAS -1);
        scanf("%d", &v);

        // "strcmp" is "string compare, (ver no notion)
        if((s >= 0 && s < SETORES) && (v >= 0 && v < VAGAS) && (strcmp(todasVagas[s][v].placa, "-") == 0)) {
          do {
            printf("Digite a placa do veículo (máx. 8 caracteres, ex: HNW-1415): ");
            // consome o '\n' do scanf anterior
            getchar();
            scanf("%s", verificandoPlaca);
            
            if(strlen(verificandoPlaca) > 8) {
              printf("❌ Placa inválida! Digite no máximo 8 caracteres.\n\n");
            } else {
              pi = -1; pj = -1;
  
              // verificando se essa placa já está estacionada em uma vaga
              for(i = 0; i < SETORES; i++) {
                for(j = 0; j < VAGAS; j++) {
                  if(strcmp(todasVagas[i][j].placa, verificandoPlaca) == 0) {
                    printf("❌ Esta placa de carro já está estacionada nesse estabelecimento.\n");
                    pi = i; pj = j;
                    if(pj != -1) {
                      break;
                    }
                  }
                }
  
                if(pi != -1) {
                  break;
                }
              } 
  
              // armazenando a placa inserida pelo usuário
              if(pi == -1) {
                  strcpy(todasVagas[s][v].placa, verificandoPlaca);
              }
            }

          } while (strlen(verificandoPlaca) > 8);

          if(pi == -1) {
            todasVagas[s][v].entrada = time(NULL);
            printf(
              "✅ Veículo %s estacionado na vaga [%d][%d].\n",
              todasVagas[s][v].placa, s, v 
            );
          }

        } else if((s >= SETORES) || (v >= VAGAS)) {
          printf("❌ Vaga inexistente.\n");

        } else if (strcmp(todasVagas[s][v].placa, "-") != 0) {
          printf("❌ Vaga já ocupada, tente novamente.\n");
        }

        break;
      
      case 2: 
        printf("Digite a placa do carro para remover da vaga (máx. 8 caracteres, ex: HNW-1415): ");
        getchar();
        scanf("%s", busca);
        pi = -1; pj = -1;

        for(i = 0; i < SETORES; i++) {
          for(j = 0; j < VAGAS; j++) {
            if(strcmp(todasVagas[i][j].placa, busca) == 0) {
              pi = i; pj = j;
              break;
            }
          }
          if(pi != -1) {
            break;
          }
        }

        if(pi != -1) {
          strcpy(todasVagas[pi][pj].placa, "-");
          printf("Carro %s removido da vaga[%d][%d].\n", busca, pi, pj);
          
          tempo = (int)(time(NULL) - todasVagas[pi][pj].entrada);
          valorPagar = (float)tempo / 3600 * valorHora;

          printf(
            "Tempo em minutos: %.2f\n"
            "Valor a pagar: R$%.2f\n",
            (float)tempo / 60, valorPagar
          );
          strcpy(todasVagas[pi][pj].placa, "-");

        } else {
            if(strlen(busca) > 8) {
              printf("❌ Excedido o número de caracteres, tente novamente.\n");
            } else {
              printf("❌ Placa do carro não encontrada.\n");
            }
        }
        break;

      case 3:
        printf("Saindo do sistema...\n");
        break;
      
      default:
        printf("❌ Opção inválida.\n");
    }

    if(op != 3) {
      printf("Pressione enter para continuar...");
      getchar();
      getchar();
    }

  } while(op != 3);

  return 0;
}