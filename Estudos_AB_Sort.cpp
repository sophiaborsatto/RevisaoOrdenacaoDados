#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>

#define MAX 100

/*
   Código de estudo sobre algoritmos de ordenação.
   Feito em estilo simples, usando as bibliotecas pedidas.

   Tópicos abordados:
   - troca de valores
   - impressão de vetor
   - cópia de vetor
   - Insertion Sort
   - Selection Sort
   - Bubble Sort
   - Merge Sort
   - Quick Sort
   - Busca Linear
   - Busca Binária
   - medição de tempo com clock()
*/

void trocar(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void copiarVetor(int origem[], int destino[], int n) {
    for (int i = 0; i < n; i++) {
        destino[i] = origem[i];
    }
}

void mostrarVetor(int vetor[], int n) {
    printf("[ ");
    for (int i = 0; i < n; i++) {
        printf("%d ", vetor[i]);
    }
    printf("]\n");
}

void preencherAleatorio(int vetor[], int n) {
    for (int i = 0; i < n; i++) {
        vetor[i] = rand() % 100;
    }
}

/* =========================
   1) INSERTION SORT
   Ideia: pega um elemento e insere na posição correta
   dentro da parte já ordenada do vetor.
   ========================= */
void insertionSort(int vetor[], int n, int mostrarPassos) {
    for (int i = 1; i < n; i++) {
        int chave = vetor[i];
        int j = i - 1;

        while (j >= 0 && vetor[j] > chave) {
            vetor[j + 1] = vetor[j];
            j--;
        }

        vetor[j + 1] = chave;

        if (mostrarPassos) {
            printf("Passo %d do Insertion Sort: ", i);
            mostrarVetor(vetor, n);
        }
    }
}

/* =========================
   2) SELECTION SORT
   Ideia: procura o menor elemento e coloca na posição certa.
   ========================= */
void selectionSort(int vetor[], int n, int mostrarPassos) {
    for (int i = 0; i < n - 1; i++) {
        int menor = i;

        for (int j = i + 1; j < n; j++) {
            if (vetor[j] < vetor[menor]) {
                menor = j;
            }
        }

        if (menor != i) {
            trocar(&vetor[i], &vetor[menor]);
        }

        if (mostrarPassos) {
            printf("Passo %d do Selection Sort: ", i + 1);
            mostrarVetor(vetor, n);
        }
    }
}

/* =========================
   3) BUBBLE SORT
   Ideia: compara vizinhos e troca se estiverem fora de ordem.
   O maior valor vai "subindo" para o final.
   ========================= */
void bubbleSort(int vetor[], int n, int mostrarPassos) {
    for (int i = 0; i < n - 1; i++) {
        int houveTroca = 0;

        for (int j = 0; j < n - 1 - i; j++) {
            if (vetor[j] > vetor[j + 1]) {
                trocar(&vetor[j], &vetor[j + 1]);
                houveTroca = 1;
            }
        }

        if (mostrarPassos) {
            printf("Passo %d do Bubble Sort: ", i + 1);
            mostrarVetor(vetor, n);
        }

        if (!houveTroca) {
            break;
        }
    }
}

/* =========================
   4) MERGE SORT
   Ideia: divide o vetor em partes menores,
   ordena cada parte e depois junta.
   ========================= */
void merge(int vetor[], int inicio, int meio, int fim, int mostrarPassos, int nTotal) {
    int tamanhoEsq = meio - inicio + 1;
    int tamanhoDir = fim - meio;

    int *esq = (int *)malloc(tamanhoEsq * sizeof(int));
    int *dir = (int *)malloc(tamanhoDir * sizeof(int));

    if (esq == NULL || dir == NULL) {
        printf("Erro ao alocar memória no merge.\n");
        free(esq);
        free(dir);
        return;
    }

    for (int i = 0; i < tamanhoEsq; i++) {
        esq[i] = vetor[inicio + i];
    }

    for (int j = 0; j < tamanhoDir; j++) {
        dir[j] = vetor[meio + 1 + j];
    }

    int i = 0, j = 0, k = inicio;

    while (i < tamanhoEsq && j < tamanhoDir) {
        if (esq[i] <= dir[j]) {
            vetor[k] = esq[i];
            i++;
        } else {
            vetor[k] = dir[j];
            j++;
        }
        k++;
    }

    while (i < tamanhoEsq) {
        vetor[k] = esq[i];
        i++;
        k++;
    }

    while (j < tamanhoDir) {
        vetor[k] = dir[j];
        j++;
        k++;
    }

    if (mostrarPassos) {
        printf("Merge de %d até %d: ", inicio, fim);
        mostrarVetor(vetor, nTotal);
    }

    free(esq);
    free(dir);
}

void mergeSort(int vetor[], int inicio, int fim, int mostrarPassos, int nTotal) {
    if (inicio < fim) {
        int meio = (inicio + fim) / 2;

        mergeSort(vetor, inicio, meio, mostrarPassos, nTotal);
        mergeSort(vetor, meio + 1, fim, mostrarPassos, nTotal);
        merge(vetor, inicio, meio, fim, mostrarPassos, nTotal);
    }
}

/* =========================
   5) QUICK SORT
   Ideia: escolhe um pivô, separa menores à esquerda
   e maiores à direita.
   ========================= */
int particionar(int vetor[], int inicio, int fim, int mostrarPassos, int nTotal) {
    int pivo = vetor[fim];
    int i = inicio - 1;

    for (int j = inicio; j < fim; j++) {
        if (vetor[j] < pivo) {
            i++;
            trocar(&vetor[i], &vetor[j]);
        }
    }

    trocar(&vetor[i + 1], &vetor[fim]);

    if (mostrarPassos) {
        printf("Partição com pivô %d: ", pivo);
        mostrarVetor(vetor, nTotal);
    }

    return i + 1;
}

void quickSort(int vetor[], int inicio, int fim, int mostrarPassos, int nTotal) {
    if (inicio < fim) {
        int posPivo = particionar(vetor, inicio, fim, mostrarPassos, nTotal);

        quickSort(vetor, inicio, posPivo - 1, mostrarPassos, nTotal);
        quickSort(vetor, posPivo + 1, fim, mostrarPassos, nTotal);
    }
}

/* =========================
   6) BUSCA LINEAR
   Procura elemento do começo ao fim.
   ========================= */
int buscaLinear(int vetor[], int n, int valor) {
    for (int i = 0; i < n; i++) {
        if (vetor[i] == valor) {
            return i;
        }
    }
    return -1;
}

/* =========================
   7) BUSCA BINÁRIA
   Só funciona em vetor ordenado.
   ========================= */
int buscaBinaria(int vetor[], int n, int valor) {
    int inicio = 0;
    int fim = n - 1;

    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;

        if (vetor[meio] == valor) {
            return meio;
        } else if (valor < vetor[meio]) {
            fim = meio - 1;
        } else {
            inicio = meio + 1;
        }
    }

    return -1;
}

void executarOrdenacao(int opcao, int original[], int n, int mostrarPassos) {
    int copia[MAX];
    copiarVetor(original, copia, n);

    printf("\nVetor original: ");
    mostrarVetor(copia, n);

    clock_t inicioTempo = clock();

    switch (opcao) {
        case 1:
            insertionSort(copia, n, mostrarPassos);
            break;
        case 2:
            selectionSort(copia, n, mostrarPassos);
            break;
        case 3:
            bubbleSort(copia, n, mostrarPassos);
            break;
        case 4:
            mergeSort(copia, 0, n - 1, mostrarPassos, n);
            break;
        case 5:
            quickSort(copia, 0, n - 1, mostrarPassos, n);
            break;
        default:
            printf("Opção inválida.\n");
            return;
    }

    clock_t fimTempo = clock();
    double tempoMs = ((double)(fimTempo - inicioTempo) * 1000.0) / CLOCKS_PER_SEC;

    printf("Vetor ordenado: ");
    mostrarVetor(copia, n);
    printf("Tempo gasto: %.3f ms\n", tempoMs);
}

void explicarAlgoritmo(int opcao) {
    printf("\n------------------------------\n");
    switch (opcao) {
        case 1:
            printf("INSERTION SORT\n");
            printf("Ideia: pega um número e insere na posição correta.\n");
            printf("Bom para entender deslocamento de elementos.\n");
            printf("Complexidade média: O(n^2).\n");
            break;
        case 2:
            printf("SELECTION SORT\n");
            printf("Ideia: encontra o menor valor e coloca no começo.\n");
            printf("Bom para entender comparação e seleção.\n");
            printf("Complexidade: O(n^2).\n");
            break;
        case 3:
            printf("BUBBLE SORT\n");
            printf("Ideia: compara vizinhos e troca quando necessário.\n");
            printf("Bom para entender trocas entre posições próximas.\n");
            printf("Complexidade média: O(n^2).\n");
            break;
        case 4:
            printf("MERGE SORT\n");
            printf("Ideia: divide o vetor, ordena as partes e depois junta.\n");
            printf("Ótimo para entender recursão e divisão e conquista.\n");
            printf("Complexidade: O(n * log2(n)).\n");
            break;
        case 5:
            printf("QUICK SORT\n");
            printf("Ideia: escolhe um pivô e separa menores e maiores.\n");
            printf("Muito importante para aprender partição.\n");
            printf("Média: O(n * log2(n)); pior caso: O(n^2).\n");
            break;
        default:
            printf("Algoritmo não encontrado.\n");
    }
    printf("------------------------------\n");
}

int main() {
    int vetor[MAX];
    int n, escolha, mostrarPassos, modoEntrada;

    srand((unsigned int)time(NULL));

    printf("=== ESTUDO DE ORDENAÇÃO EM C++ (ESTILO C) ===\n");
    printf("\nEsse programa mostra como funcionam:\n");
    printf("1. Insertion Sort\n");
    printf("2. Selection Sort\n");
    printf("3. Bubble Sort\n");
    printf("4. Merge Sort\n");
    printf("5. Quick Sort\n");
    printf("6. Busca Linear\n");
    printf("7. Busca Binária\n");

    printf("\nDigite o tamanho do vetor (máximo %d): ", MAX);
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Tamanho inválido.\n");
        return 0;
    }

    printf("\nComo deseja preencher o vetor?\n");
    printf("1. Digitar manualmente\n");
    printf("2. Gerar valores aleatórios\n");
    printf("Escolha: ");
    scanf("%d", &modoEntrada);

    if (modoEntrada == 1) {
        for (int i = 0; i < n; i++) {
            printf("vetor[%d] = ", i);
            scanf("%d", &vetor[i]);
        }
    } else {
        preencherAleatorio(vetor, n);
        printf("\nVetor gerado: ");
        mostrarVetor(vetor, n);
    }

    do {
        printf("\n===== MENU =====\n");
        printf("1. Insertion Sort\n");
        printf("2. Selection Sort\n");
        printf("3. Bubble Sort\n");
        printf("4. Merge Sort\n");
        printf("5. Quick Sort\n");
        printf("6. Busca Linear\n");
        printf("7. Busca Binária\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        scanf("%d", &escolha);

        if (escolha >= 1 && escolha <= 5) {
            explicarAlgoritmo(escolha);
            printf("Deseja mostrar o passo a passo? (1 = sim, 0 = não): ");
            scanf("%d", &mostrarPassos);
            executarOrdenacao(escolha, vetor, n, mostrarPassos);
        } else if (escolha == 6) {
            int valor;
            printf("\nDigite o valor a procurar: ");
            scanf("%d", &valor);
            int pos = buscaLinear(vetor, n, valor);
            if (pos != -1) {
                printf("Valor encontrado na posição %d do vetor original.\n", pos);
            } else {
                printf("Valor não encontrado no vetor original.\n");
            }
        } else if (escolha == 7) {
            int valor;
            int copia[MAX];
            copiarVetor(vetor, copia, n);
            quickSort(copia, 0, n - 1, 0, n);

            printf("\nPara busca binária, o vetor precisa estar ordenado.\n");
            printf("Vetor ordenado usado na busca: ");
            mostrarVetor(copia, n);

            printf("Digite o valor a procurar: ");
            scanf("%d", &valor);
            int pos = buscaBinaria(copia, n, valor);
            if (pos != -1) {
                printf("Valor encontrado na posição %d do vetor ordenado.\n", pos);
            } else {
                printf("Valor não encontrado no vetor ordenado.\n");
            }
        } else if (escolha != 0) {
            printf("Opção inválida.\n");
        }

    } while (escolha != 0);

    printf("\nPrograma encerrado.\n");
    return 0;
}
=============================================================================================
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>

/*
    ARVORE BINARIA - MATERIAL DE ESTUDO

    Feito em C++ com estilo próximo de C, usando:
    #include <stdio.h>
    #include <time.h>
    #include <stdlib.h>
    #include <math.h>

    Objetivo:
    - Entender o que é um nó
    - Inserir valores em uma Árvore Binária de Busca (ABB / BST)
    - Percorrer a árvore em:
        1) Pré-ordem
        2) Em ordem
        3) Pós-ordem
    - Buscar valor
    - Contar nós
    - Contar folhas
    - Calcular altura
    - Ver um exemplo pronto para estudar
*/

struct No
{
    int valor;
    No *esq;
    No *dir;
};

/* Cria um novo nó */
No *criarNo(int valor)
{
    No *novo = (No *)malloc(sizeof(No));

    if (novo == NULL)
    {

        printf("Erro ao alocar memória.\n");
        exit(1);
    }

    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;

    return novo;
}

/*
    Inserção em Árvore Binária de Busca:
    - valores menores vão para a esquerda
    - valores maiores vão para a direita
*/
No *inserir(No *raiz, int valor)
{
    if (raiz == NULL)
    {
        return criarNo(valor);
    }

    if (valor < raiz->valor)
    {
        raiz->esq = inserir(raiz->esq, valor);
    }
    else if (valor > raiz->valor)
    {
        raiz->dir = inserir(raiz->dir, valor);
    }
    else
    {
        printf("Valor %d já existe na árvore.\n", valor);
    }

    return raiz;
}

/* Pré-ordem: raiz -> esquerda -> direita */
void preOrdem(No *raiz)
{
    if (raiz != NULL)
    {
        printf("%d ", raiz->valor);
        preOrdem(raiz->esq);
        preOrdem(raiz->dir);
    }
}

/* Em ordem: esquerda -> raiz -> direita */
void emOrdem(No *raiz)
{
    if (raiz != NULL)
    {
        emOrdem(raiz->esq);
        printf("%d ", raiz->valor);
        emOrdem(raiz->dir);
    }
}

/* Pós-ordem: esquerda -> direita -> raiz */
void posOrdem(No *raiz)
{
    if (raiz != NULL)
    {
        posOrdem(raiz->esq);
        posOrdem(raiz->dir);
        printf("%d ", raiz->valor);
    }
}

/* Busca um valor na árvore */
No *buscar(No *raiz, int valor)
{
    if (raiz == NULL)
    {
        return NULL;
    }

    if (valor == raiz->valor)
    {
        return raiz;
    }

    if (valor < raiz->valor)
    {
        return buscar(raiz->esq, valor);
    }
    else
    {
        return buscar(raiz->dir, valor);
    }
}

/* Conta quantos nós existem */
int contarNos(No *raiz)
{
    if (raiz == NULL)
    {
        return 0;
    }

    return 1 + contarNos(raiz->esq) + contarNos(raiz->dir);
}

/* Conta quantas folhas existem (nó sem filhos) */
int contarFolhas(No *raiz)
{
    if (raiz == NULL)
    {
        return 0;
    }

    if (raiz->esq == NULL && raiz->dir == NULL)
    {
        return 1;
    }

    return contarFolhas(raiz->esq) + contarFolhas(raiz->dir);
}

/*
    Altura da árvore:
    - árvore vazia = -1
    - árvore com apenas a raiz = 0
*/
int altura(No *raiz)
{
    if (raiz == NULL)
    {
        return -1;
    }

    int altEsq = altura(raiz->esq);
    int altDir = altura(raiz->dir);

    return 1 + (int)fmax((double)altEsq, (double)altDir);
}

/* Mostra a árvore "deitada" para facilitar a visualização */
void mostrarArvore(No *raiz, int nivel)
{
    if (raiz == NULL)
    {
        return;
    }

    mostrarArvore(raiz->dir, nivel + 1);

    for (int i = 0; i < nivel; i++)
    {
        printf("    ");
    }
    printf("%d\n", raiz->valor);

    mostrarArvore(raiz->esq, nivel + 1);
}

/* Libera memória de toda a árvore */
void liberarArvore(No *raiz)
{
    if (raiz != NULL)
    {
        liberarArvore(raiz->esq);
        liberarArvore(raiz->dir);
        free(raiz);
    }
}

/* Cria uma árvore de exemplo para estudo */
No *montarArvoreExemplo()
{
    /*
            50
          /    \
        30      70
       /  \    /  \
     20   40  60   80

        Pré-ordem: 50 30 20 40 70 60 80
        Em ordem:  20 30 40 50 60 70 80
        Pós-ordem: 20 40 30 60 80 70 50
    */

    No *raiz = NULL;
    raiz = inserir(raiz, 50);
    raiz = inserir(raiz, 30);
    raiz = inserir(raiz, 70);
    raiz = inserir(raiz, 20);
    raiz = inserir(raiz, 40);
    raiz = inserir(raiz, 60);
    raiz = inserir(raiz, 80);

    return raiz;
}

/* Insere vários valores digitados pelo usuário */
No *inserirVarios(No *raiz)
{
    int quantidade, valor;

    printf("Quantos valores deseja inserir? ");
    scanf("%d", &quantidade);

    for (int i = 0; i < quantidade; i++)
    {
        printf("Digite o %dº valor: ", i + 1);
        scanf("%d", &valor);
        raiz = inserir(raiz, valor);
    }

    return raiz;
}

/* Mostra todos os percursos de uma vez */
void mostrarPercursos(No *raiz)
{
    if (raiz == NULL)
    {
        printf("A árvore está vazia.\n");
        return;
    }

    printf("\nPré-ordem: ");
    preOrdem(raiz);

    printf("\nEm ordem: ");
    emOrdem(raiz);

    printf("\nPós-ordem: ");
    posOrdem(raiz);

    printf("\n");
}

/* Pequena explicação dos percursos */
void explicarPercursos()
{
    printf("\n=== EXPLICAÇÃO RÁPIDA DOS PERCURSOS ===\n");
    printf("1) Pré-ordem  = RAIZ -> ESQUERDA -> DIREITA\n");
    printf("   Muito usado quando queremos visitar a raiz primeiro.\n\n");

    printf("2) Em ordem   = ESQUERDA -> RAIZ -> DIREITA\n");
    printf("   Em uma Árvore Binária de Busca, esse percurso mostra os valores em ordem crescente.\n\n");

    printf("3) Pós-ordem  = ESQUERDA -> DIREITA -> RAIZ\n");
    printf("   Muito usado quando queremos processar os filhos antes da raiz.\n");
}

int main()
{
    No *raiz = NULL;
    int opcao, valor;
    clock_t inicio, fim;
    double tempo;

    do
    {
        printf("\n========================================\n");
        printf("   ESTUDO - ÁRVORE BINÁRIA / ABB\n");
        printf("========================================\n");
        printf("1 - Carregar árvore de exemplo\n");
        printf("2 - Inserir valores manualmente\n");
        printf("3 - Mostrar árvore\n");
        printf("4 - Percorrer em pré-ordem\n");
        printf("5 - Percorrer em ordem\n");
        printf("6 - Percorrer em pós-ordem\n");
        printf("7 - Mostrar todos os percursos\n");
        printf("8 - Buscar valor\n");
        printf("9 - Contar nós\n");
        printf("10 - Contar folhas\n");
        printf("11 - Mostrar altura da árvore\n");
        printf("12 - Explicar percursos\n");
        printf("13 - Limpar árvore atual\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:
            liberarArvore(raiz);
            raiz = montarArvoreExemplo();
            printf("\nÁrvore de exemplo carregada com sucesso.\n");
            printf("Valores inseridos: 50, 30, 70, 20, 40, 60, 80\n");
            break;

        case 2:
            raiz = inserirVarios(raiz);
            break;

        case 3:
            if (raiz == NULL)
            {
                printf("A árvore está vazia.\n");
            }
            else
            {
                printf("\nÁrvore atual (visualização lateral):\n\n");
                mostrarArvore(raiz, 0);
            }
            break;

        case 4:
            if (raiz == NULL)
            {
                printf("A árvore está vazia.\n");
            }
            else
            {
                inicio = clock();
                printf("Pré-ordem: ");
                preOrdem(raiz);
                fim = clock();
                tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
                printf("\nTempo: %.8f segundos\n", tempo);
            }
            break;

        case 5:
            if (raiz == NULL)
            {
                printf("A árvore está vazia.\n");
            }
            else
            {
                inicio = clock();
                printf("Em ordem: ");
                emOrdem(raiz);
                fim = clock();
                tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
                printf("\nTempo: %.8f segundos\n", tempo);
            }
            break;

        case 6:
            if (raiz == NULL)
            {
                printf("A árvore está vazia.\n");
            }
            else
            {
                inicio = clock();
                printf("Pós-ordem: ");
                posOrdem(raiz);
                fim = clock();
                tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
                printf("\nTempo: %.8f segundos\n", tempo);
            }
            break;

        case 7:
            mostrarPercursos(raiz);
            break;

        case 8:
            if (raiz == NULL)
            {
                printf("A árvore está vazia.\n");
            }
            else
            {
                printf("Digite o valor que deseja buscar: ");
                scanf("%d", &valor);

                if (buscar(raiz, valor) != NULL)
                {
                    printf("Valor %d encontrado na árvore.\n", valor);
                }
                else
                {
                    printf("Valor %d não encontrado.\n", valor);
                }
            }
            break;

        case 9:
            printf("Quantidade de nós: %d\n", contarNos(raiz));
            break;

        case 10:
            printf("Quantidade de folhas: %d\n", contarFolhas(raiz));
            break;

        case 11:
            printf("Altura da árvore: %d\n", altura(raiz));
            break;

        case 12:
            explicarPercursos();
            break;

        case 13:
            liberarArvore(raiz);
            raiz = NULL;
            printf("Árvore apagada com sucesso.\n");
            break;

        case 0:
            printf("Encerrando o programa...\n");
            break;

        default:
            printf("Opção inválida.\n");
        }

    } while (opcao != 0);

    liberarArvore(raiz);
    return 0;
}
