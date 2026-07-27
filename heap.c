#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 300000

long comparacoes = 0, trocas = 0;

void heapify(int arr[], int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    comparacoes++;
    if (left < n && arr[left] > arr[largest])
        largest = left;

    comparacoes++;
    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i)
    {
        int swap = arr[i];
        arr[i] = arr[largest];
        arr[largest] = swap;
        trocas++;

        heapify(arr, n, largest);
    }
}

void heapSort(int arr[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i > 0; i--)
    {
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        trocas++;

        heapify(arr, i, 0);
    }
}

void fillArray(int arr[], int size, int seedOffset)
{
    srand(time(NULL) + seedOffset);
    for (int i = 0; i < size; i++)
    {
        arr[i] = rand() % 1000;
    }
}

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

double calculateExecutionTime(int arr[], int size)
{
    clock_t start, end;
    double cpu_time_used;

    start = clock();
    heapSort(arr, size);
    end = clock();

    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    return cpu_time_used;
}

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

    FILE *arquivoTempo = fopen("heap_tempo.txt", "w");

    if (arquivoTempo == NULL)
    {
        printf("Erro ao abrir o arquivo de tempo!\n");
        return 1;
    }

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

    salvarResultados("heap_comparacoes.txt", comparacoesRes, execucoes);
    salvarResultados("heap_trocas.txt", trocasRes, execucoes);

    fclose(arquivoTempo);
    printf("\nOs resultados foram salvos em arquivos .txt.\n");

    return 0;
}