#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
// define o número maximo dos componentes, pode ser modificado aqui, usei pra teste
#define MAX 20

//  Struct
typedef struct {
    char nome[30];
    char tipo[20];
    int prioridade;
} Componente;


//  função de printar os componentes, recebe a lista de componentes e o número de itens na lista
void mostrarComponentes(Componente vet[], int n) {
    printf("\n=== LISTA DE COMPONENTES ===\n");
    for (int i = 0; i < n; i++) {
        printf("%d. Nome: %-20s | Tipo: %-15s | Prioridade: %d\n",
               i + 1, vet[i].nome, vet[i].tipo, vet[i].prioridade);
    }
    printf("=============================\n");
}


//  função de cadastrar, recebe a lista de itens e a qtd de itens que já estão na lista, atualizando no final
void cadastrarComponentes(Componente vet[], int *n) {
    int qtd;

    printf("Quantos componentes quer cadastrar (1-20)? ");
    scanf("%d", &qtd);
    // cai remover o \n do scan
    getchar();

    if (qtd < 1 || qtd > 20) {
        printf("Quantidade invalida.\n");
        return;
    }

    for (int i = 0; i < qtd; i++) {
        printf("\n--- Componente %d ---\n", i + 1);

        printf("Nome: ");
        fgets(vet[i].nome, sizeof(vet[i].nome), stdin);
        vet[i].nome[strcspn(vet[i].nome, "\n")] = '\0';
        // strcspn para remover \n do fgets

        printf("Tipo: ");
        fgets(vet[i].tipo, sizeof(vet[i].tipo), stdin);
        vet[i].tipo[strcspn(vet[i].tipo, "\n")] = '\0';

        printf("Prioridade (1 a 10): ");
        scanf("%d", &vet[i].prioridade);
        getchar();
    }

    *n = qtd;
    // aqui a qtd é atualizada
}



//  bubble sort para nomes, recebe a lista e numero de itens
int bubbleSortNome(Componente vet[], int n) {
    // salva variavel de comparações feitas
    int comparacoes = 0;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            comparacoes++;
            // compara cada item com a função strcmp que retorna 1 se o nome vier depois do alfabeto
            if (strcmp(vet[j].nome, vet[j + 1].nome) > 0) {
                // troca
                Componente temp = vet[j];
                vet[j] = vet[j + 1];
                vet[j + 1] = temp;
            }
        }
    }
    // volta qtd de comparacoes
    return comparacoes;
}


//  insertion sort para tipo, recebe lista e qtd de itens
int insertionSortTipo(Componente vet[], int n) {
    // salva variavel de comparações feitas
    int comparacoes = 0;

    for (int i = 1; i < n; i++) {
        Componente chave = vet[i];
        // elemento para salvar o componente para troca
        int j = i - 1;
        // indice do ulitmo elemento

        while (j >= 0) {
            comparacoes++;
            // strcmp vai comparar e retornar negativo se o tipo chave alfabeticamente vir antes
            if (strcmp(chave.tipo, vet[j].tipo) < 0) {
                // conduz a ordenação
                vet[j + 1] = vet[j];
                j--;
            } else {
                break;
            }
        }
        
        // coloca a chave na posição correta
        vet[j + 1] = chave;
    }

    return comparacoes;
}



//  selection sort para prioridade, recebe a lista e o número de itens
int selectionSortPrioridade(Componente vet[], int n) {
    int comparacoes = 0;

    for (int i = 0; i < n - 1; i++) {
        // variavel que guarda o menor numero encontrado ate agora
        int min = i;

        for (int j = i + 1; j < n; j++) {
            comparacoes++;
            //compara as prioridades e se alguem tiver prioridade menor atualiza o min
            if (vet[j].prioridade < vet[min].prioridade) {
                min = j;
            }
        }
        // se o menor numero não estiver no i troca
        if (min != i) {
            Componente temp = vet[i];
            vet[i] = vet[min];
            vet[min] = temp;
        }
    }

    return comparacoes;
}


//  busca binaria pelo nome, que recebe a lista, numero de itens e o nome buscado
int buscaBinariaPorNome(Componente vet[], int n, char nomeBuscado[]) {
    // primeira e ultima posição do vetor
    int inicio = 0;
    int fim = n - 1;

    // desta forma pois se inicio passar de fim termina.
    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;

        // string compare de novo, se ele retorna 0 significa que os dois itens são iguais
        int cmp = strcmp(nomeBuscado, vet[meio].nome);

        if (cmp == 0) {
            return meio;
        }
        else if (cmp < 0) {
            fim = meio - 1;
        }
        else {
            inicio = meio + 1;
        }
    }
    // se não achar, retorna -1
    return -1;
}

//  mede o tempo do algoritmo e pega as comparações feitas, recebe a lista, numero de itens, ponteiro de comparações e um ponteiro para função usada ex; bubbleSortNome. ele executa o codigo dentro de si enquanto usa o clock_t para contagem de ciclos
double medirTempo(int (*alg)(Componente[], int), Componente vet[], int n, int *comparacoes) {
    clock_t inicio, fim;

    inicio = clock();
    *comparacoes = alg(vet, n);
    fim = clock();

    return ((double)(fim - inicio)) / CLOCKS_PER_SEC;
}


//  menu
int main() {
    Componente lista[MAX];
    int quantidade = 0;

    int opcao;

    do {
        printf("\n===== TORRE DE FUGA — MENU =====\n");
        printf("1. Cadastrar componentes\n");
        printf("2. Mostrar componentes\n");
        printf("3. Ordenar por nome (Bubble Sort)\n");
        printf("4. Ordenar por tipo (Insertion Sort)\n");
        printf("5. Ordenar por prioridade (Selection Sort)\n");
        printf("6. Busca binaria por nome\n");
        printf("7. Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        // get char pra remover o \n do scanf
        getchar();

        if (opcao == 1) {
            cadastrarComponentes(lista, &quantidade);
        }

        else if (opcao == 2) {
            mostrarComponentes(lista, quantidade);
        }

        else if (opcao == 3) {
            int comp;
            double tempo = medirTempo(bubbleSortNome, lista, quantidade, &comp);
            printf("\nBubble Sort concluido!\nComparacoes: %d\nTempo: %.6f s\n", comp, tempo);
        }

        else if (opcao == 4) {
            int comp;
            double tempo = medirTempo(insertionSortTipo, lista, quantidade, &comp);
            printf("\nInsertion Sort concluido!\nComparacoes: %d\nTempo: %.6f s\n", comp, tempo);
        }

        else if (opcao == 5) {
            int comp;
            double tempo = medirTempo(selectionSortPrioridade, lista, quantidade, &comp);
            printf("\nSelection Sort concluido!\nComparacoes: %d\nTempo: %.6f s\n", comp, tempo);
        }

        else if (opcao == 6) {
            char nomeBuscado[30];
            printf("Digite o nome para busca binaria: ");
            fgets(nomeBuscado, 30, stdin);
            nomeBuscado[strcspn(nomeBuscado, "\n")] = '\0';

            int pos = buscaBinariaPorNome(lista, quantidade, nomeBuscado);

            if (pos == -1)
                printf("Componente nao encontrado!\n");
            else {
                printf("Encontrado na posicao %d:\n", pos + 1);
                printf("Nome: %s | Tipo: %s | Prioridade: %d\n",
                       lista[pos].nome, lista[pos].tipo, lista[pos].prioridade);
            }
        }

    } while (opcao != 7);

    return 0;
}
