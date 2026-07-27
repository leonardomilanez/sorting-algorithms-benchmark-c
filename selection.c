#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 300000 // Definindo o tamanho máximo do vetor

long comparacoes = 0, trocas = 0;

// Função para realizar o Selection Sort
void selectionSort(int arr[], int n)
{
    int i, j, min_idx;
    for (i = 0; i < n - 1; i++)
    {
        min_idx = i;
        for (j = i + 1; j < n; j++)
        {
            comparacoes++;
            if (arr[j] < arr[min_idx])
            {
                min_idx = j;
            }
        }
        if (min_idx != i)
        {
            int temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
            trocas++;
        }
    }
}

// Função para preencher o vetor com números aleatórios
void fillArray(int arr[], int size, int seedOffset)
{
    srand(time(NULL) + seedOffset);
    for (int i = 0; i < size; i++)
    {
        arr[i] = rand() % 1000;
    }
}

// Função para exibir o menu e obter o tamanho do vetor
int menu()
{
    int choice;
    printf("Escolha o tamanho do vetor:\n");
    printf("1. 100 elementos\n");
    printf("2. 1.000 elementos\n");
    printf("3. 5.000 elementos\n");
    printf("4. 10.000 elementos\n");
    printf("5. 50.000 elementos\n");
    printf("6. 100.000 elementos\n");
    printf("7. 200.000 elementos\n");
    printf("8. 300.000 elementos\n");
    printf("Digite sua escolha: ");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        return 100;
    case 2:
        return 1000;
    case 3:
        return 5000;
    case 4:
        return 10000;
    case 5:
        return 50000;
    case 6:
        return 100000;
    case 7:
        return 200000;
    case 8:
        return 300000;
    default:
        printf("Escolha inválida, definindo vetor com 100 elementos.\n");
        return 100;
    }
}

// Função para calcular o tempo de execução
double calculateExecutionTime(int arr[], int size)
{
    clock_t start, end;
    double cpu_time_used;

    start = clock();
    selectionSort(arr, size); // Executa o algoritmo de ordenação
    end = clock();

    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    return cpu_time_used;
}

// Função para salvar os resultados de comparações e trocas
void salvarResultados(char *filename, long resultados[], int execucoes)
{
    FILE *f = fopen(filename, "w");
    for (int i = 0; i < execucoes; i++)
    {
        fprintf(f, "%ld\n", resultados[i]);
    }
    fclose(f);
}

int main()
{
    int arr[MAX];
    int size, execucoes = 10;
    double time_spent;
    long comparacoesRes[10], trocasRes[10];

    size = menu();

    FILE *arquivoTempo = fopen("selection_tempo.txt", "w");

    if (arquivoTempo == NULL)
    {
        printf("Erro ao abrir o arquivo de tempo!\n");
        return 1;
    }

    // Executa o algoritmo 10 vezes e grava o tempo, comparações e trocas
    for (int i = 0; i < execucoes; i++)
    {
        fillArray(arr, size, i);
        comparacoes = 0;
        trocas = 0;

        time_spent = calculateExecutionTime(arr, size);
        comparacoesRes[i] = comparacoes;
        trocasRes[i] = trocas;

        fprintf(arquivoTempo, "%f\n", time_spent);
    }

    salvarResultados("selection_comparacoes.txt", comparacoesRes, execucoes);
    salvarResultados("selection_trocas.txt", trocasRes, execucoes);

    fclose(arquivoTempo);
    printf("\nOs resultados foram salvos em arquivos .txt.\n");

    return 0;
}
