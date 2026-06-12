#include <stdio.h>
#include <string.h>

#define MAX_ESTUDANTES 100

/* Estrutura que representa um estudante */
typedef struct {
    int matricula;
    char nome[50];
    float nota;
} Estudante;



int lerFicheiro(const char *nomeFicheiro, Estudante lista[], int max) {
    FILE *f;
    int count;

    f = fopen(nomeFicheiro, "r");
    if (f == NULL) {
        printf("Erro: nao foi possivel abrir o ficheiro %s\n", nomeFicheiro);
        return -1;
    }

    count = 0;
    while (count < max &&
           fscanf(f, "%d %49s %f", &lista[count].matricula,
                  lista[count].nome, &lista[count].nota) == 3) {
        count++;
    }

    fclose(f);
    return count;
}

int gravarFicheiroTexto(const char *nomeFicheiro, Estudante lista[], int total) {
    FILE *f;
    int i;

    f = fopen(nomeFicheiro, "w");
    if (f == NULL) {
        printf("Erro: nao foi possivel criar o ficheiro %s\n", nomeFicheiro);
        return -1;
    }

    for (i = 0; i < total; i++) {
        fprintf(f, "%d %s %.1f\n", lista[i].matricula, lista[i].nome, lista[i].nota);
    }

    fclose(f);
    printf("Dados gravados com sucesso em %s\n", nomeFicheiro);
    return 0;
}

int gravarFicheiroBinario(const char *nomeFicheiro, Estudante lista[], int total) {
    FILE *f;

    f = fopen(nomeFicheiro, "wb");
    if (f == NULL) {
        printf("Erro: nao foi possivel criar o ficheiro %s\n", nomeFicheiro);
        return -1;
    }

    fwrite(lista, sizeof(Estudante), total, f);

    fclose(f);
    printf("Dados gravados com sucesso em %s\n", nomeFicheiro);
    return 0;
}

/* ===================== ORDENACAO ===================== */

void troca(Estudante *a, Estudante *b) {
    Estudante temp = *a;
    *a = *b;
    *b = temp;
}

/* criterio: 1 = matricula, 2 = nome, 3 = nota */
void bubbleSort(Estudante lista[], int total, int criterio) {
    int i, j;
    int trocar;

    for (i = 0; i < total - 1; i++) {
        for (j = 0; j < total - i - 1; j++) {
            trocar = 0;

            if (criterio == 1 && lista[j].matricula > lista[j+1].matricula) {
                trocar = 1;
            } else if (criterio == 2 && strcmp(lista[j].nome, lista[j+1].nome) > 0) {
                trocar = 1;
            } else if (criterio == 3 && lista[j].nota < lista[j+1].nota) {
                trocar = 1;
            }

            if (trocar) {
                troca(&lista[j], &lista[j+1]);
            }
        }
    }
}

void selectionSort(Estudante lista[], int total, int criterio) {
    int i, j, indiceMenor;

    for (i = 0; i < total - 1; i++) {
        indiceMenor = i;

        for (j = i + 1; j < total; j++) {
            if (criterio == 1 && lista[j].matricula < lista[indiceMenor].matricula) {
                indiceMenor = j;
            } else if (criterio == 2 && strcmp(lista[j].nome, lista[indiceMenor].nome) < 0) {
                indiceMenor = j;
            } else if (criterio == 3 && lista[j].nota > lista[indiceMenor].nota) {
                indiceMenor = j;
            }
        }

        if (indiceMenor != i) {
            troca(&lista[i], &lista[indiceMenor]);
        }
    }
}

void insertionSort(Estudante lista[], int total, int criterio) {
    int i, j;
    Estudante chave;
    int condicao;

    for (i = 1; i < total; i++) {
        chave = lista[i];
        j = i - 1;

        while (j >= 0) {
            if (criterio == 1) {
                condicao = lista[j].matricula > chave.matricula;
            } else if (criterio == 2) {
                condicao = strcmp(lista[j].nome, chave.nome) > 0;
            } else {
                condicao = lista[j].nota < chave.nota;
            }

            if (condicao) {
                lista[j+1] = lista[j];
                j--;
            } else {
                break;
            }
        }
        lista[j+1] = chave;
    }
}

/* ===================== PESQUISA ===================== */

/* Pesquisa linear por matricula. Retorna o indice ou -1 se nao encontrado */
int pesquisaLinearMatricula(Estudante lista[], int total, int matricula) {
    int i;
    for (i = 0; i < total; i++) {
        if (lista[i].matricula == matricula) {
            return i;
        }
    }
    return -1;
}

/* Pesquisa linear por nome. Retorna o indice ou -1 se nao encontrado */
int pesquisaLinearNome(Estudante lista[], int total, const char *nome) {
    int i;
    for (i = 0; i < total; i++) {
        if (strcmp(lista[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}

/* Pesquisa binaria por matricula. EXIGE lista ordenada por matricula! */
int pesquisaBinariaMatricula(Estudante lista[], int total, int matricula) {
    int inicio = 0;
    int fim = total - 1;
    int meio;

    while (inicio <= fim) {
        meio = (inicio + fim) / 2;

        if (lista[meio].matricula == matricula) {
            return meio;
        } else if (lista[meio].matricula < matricula) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }
    return -1;
}

/* ===================== FUNCOES AUXILIARES ===================== */

void mostrarLista(Estudante lista[], int total) {
    int i;

    if (total == 0) {
        printf("Nenhum estudante carregado. Use a opcao 1 primeiro.\n");
        return;
    }

    printf("\n%-10s %-20s %-5s\n", "Matricula", "Nome", "Nota");
    printf("--------------------------------------\n");
    for (i = 0; i < total; i++) {
        printf("%-10d %-20s %-5.1f\n", lista[i].matricula, lista[i].nome, lista[i].nota);
    }
}

void mostrarMenu() {
    printf("\n===== SISTEMA DE GESTAO DE ESTUDANTES =====\n");
    printf("1 - Ler ficheiro de estudantes\n");
    printf("2 - Mostrar lista de estudantes\n");
    printf("3 - Ordenar lista\n");
    printf("4 - Pesquisar estudante\n");
    printf("5 - Gravar ficheiro (texto)\n");
    printf("6 - Gravar ficheiro (binario)\n");
    printf("0 - Sair\n");
    printf("Escolha uma opcao: ");
}

/* ===================== MAIN ===================== */

int main() {
    Estudante alunos[MAX_ESTUDANTES];
    int total = 0;
    int opcao;
    int criterio, algoritmo;
    int tipoPesquisa, indice, matriculaBusca;
    char nomeBusca[50];

    do {
        mostrarMenu();
        scanf("%d", &opcao);

        switch (opcao) {

            case 1:
                total = lerFicheiro("estudantes.txt", alunos, MAX_ESTUDANTES);
                if (total >= 0) {
                    printf("Foram lidos %d estudantes.\n", total);
                }
                break;

            case 2:
                mostrarLista(alunos, total);
                break;

            case 3:
                if (total == 0) {
                    printf("Nenhum estudante carregado. Use a opcao 1 primeiro.\n");
                    break;
                }

                printf("\nOrdenar por:\n1 - Matricula (crescente)\n2 - Nome (alfabetica)\n3 - Nota (decrescente)\n");
                printf("Escolha o criterio: ");
                scanf("%d", &criterio);

                printf("\nEscolha o algoritmo:\n1 - Bubble Sort\n2 - Selection Sort\n3 - Insertion Sort\n");
                printf("Escolha o algoritmo: ");
                scanf("%d", &algoritmo);

                if (algoritmo == 1) {
                    bubbleSort(alunos, total, criterio);
                } else if (algoritmo == 2) {
                    selectionSort(alunos, total, criterio);
                } else if (algoritmo == 3) {
                    insertionSort(alunos, total, criterio);
                } else {
                    printf("Algoritmo invalido!\n");
                    break;
                }

                printf("Lista ordenada com sucesso!\n");
                mostrarLista(alunos, total);
                break;

            case 4:
                if (total == 0) {
                    printf("Nenhum estudante carregado. Use a opcao 1 primeiro.\n");
                    break;
                }

                printf("\nPesquisar por:\n1 - Matricula (pesquisa linear)\n2 - Matricula (pesquisa binaria - lista deve estar ordenada por matricula)\n3 - Nome (pesquisa linear)\n");
                printf("Escolha o tipo: ");
                scanf("%d", &tipoPesquisa);

                if (tipoPesquisa == 1) {
                    printf("Digite a matricula: ");
                    scanf("%d", &matriculaBusca);
                    indice = pesquisaLinearMatricula(alunos, total, matriculaBusca);
                } else if (tipoPesquisa == 2) {
                    printf("Digite a matricula: ");
                    scanf("%d", &matriculaBusca);
                    indice = pesquisaBinariaMatricula(alunos, total, matriculaBusca);
                } else if (tipoPesquisa == 3) {
                    printf("Digite o nome: ");
                    scanf("%49s", nomeBusca);
                    indice = pesquisaLinearNome(alunos, total, nomeBusca);
                } else {
                    printf("Tipo de pesquisa invalido!\n");
                    break;
                }

                if (indice == -1) {
                    printf("Estudante nao encontrado!\n");
                } else {
                    printf("\nEstudante encontrado:\n");
                    printf("%-10s %-20s %-5s\n", "Matricula", "Nome", "Nota");
                    printf("--------------------------------------\n");
                    printf("%-10d %-20s %-5.1f\n", alunos[indice].matricula, alunos[indice].nome, alunos[indice].nota);
                }
                break;

            case 5:
                if (total == 0) {
                    printf("Nenhum estudante carregado.\n");
                } else {
                    gravarFicheiroTexto("saida.txt", alunos, total);
                }
                break;

            case 6:
                if (total == 0) {
                    printf("Nenhum estudante carregado.\n");
                } else {
                    gravarFicheiroBinario("saida.bin", alunos, total);
                }
                break;

            case 0:
                printf("A sair do programa...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}
