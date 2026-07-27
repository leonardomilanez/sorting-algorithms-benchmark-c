#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 300000

long comparacoes = 0, trocas = 0;

void merge(int arr[], int l, int m, int r)
{
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    int L[n1], R[n2];

    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    i = 0;
    j = 0;
    k = l;

    while (i < n1 && j < n2)
    {
        comparacoes++;
        if (L[i] <= R[j])
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }
        trocas++;
        k++;
    }

    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
        trocas++;
    }

    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
        trocas++;
    }
}

void mergeSort(int arr[], int l, int r)
{
    if (l < r)
    {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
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
    mergeSort(arr, 0, size - 1);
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

    FILE *arquivoTempo = fopen("merge_tempo.txt", "w");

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

    salvarResultados("merge_comparacoes.txt", comparacoesRes, execucoes);
    salvarResultados("merge_trocas.txt", trocasRes, execucoes);

    fclose(arquivoTempo);
    printf("\nOs resultados foram salvos em arquivos .txt.\n");

    return 0;
}
