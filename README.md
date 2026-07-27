# 📊 Análise e Benchmark de Algoritmos de Ordenação em C

> Estudo comparativo de desempenho, número de comparações e trocas entre algoritmos O(n²) e O(n log n) em linguagem C.

---

## 📖 Sobre o Projeto

Este projeto foi desenvolvido para a disciplina de **Análise e Projeto de Algoritmos / Estruturas de Dados**. O objetivo principal é realizar uma análise empírica e teórica comparando cinco dos principais algoritmos de ordenação da literatura em diferentes cenários de entrada (*Melhor Caso*, *Pior Caso* e *Caso Médio*).

O estudo avalia métricas cruciais de desempenho, como:
- **Tempo de execução**
- **Número de comparações de chaves**
- **Número de trocas/movimentações de elementos**

---

## ⚙️ Algoritmos Analisados

| Algoritmo | Complexidade (Médio) | Complexidade (Pior) | Estável? |
| :--- | :---: | :---: | :---: |
| **Insertion Sort** | $\mathcal{O}(n^2)$ | $\mathcal{O}(n^2)$ | Sim |
| **Selection Sort** | $\mathcal{O}(n^2)$ | $\mathcal{O}(n^2)$ | Não |
| **Merge Sort** | $\mathcal{O}(n \log n)$ | $\mathcal{O}(n \log n)$ | Sim |
| **Quick Sort** | $\mathcal{O}(n \log n)$ | $\mathcal{O}(n^2)$ | Não |
| **Heap Sort** | $\mathcal{O}(n \log n)$ | $\mathcal{O}(n \log n)$ | Não |

---

## 🛠️ Tecnologias e Ferramentas Utilizadas

- **Linguagem:** C (C99)
- **Compilador:** GCC
- **Métricas & Profiling:** `<time.h>` para medição do tempo de CPU
- **Conceitos:** Notação Big-O, Recursão, Algoritmos de Divisão e Conquista, Estruturas de Heap, Análise Empírica.

---

## 🚀 Como Compilar e Executar

Pré-requisitos

Ter o compilador GCC instalado no sistema (Linux, macOS ou Windows via MinGW/WSL).

# 1. Compilação

Navegue até a pasta do projeto e compile o algoritmo desejado via terminal:

```bash
# Para compilar o Quick Sort:
gcc src/quick.c -o quick_test

# Para compilar o Merge Sort:
gcc src/merge.c -o merge_test

# Para compilar o Heap Sort:
gcc src/heap.c -o heap_test

# Para compilar o Insertion Sort:
gcc src/insertion.c -o insertion_test

# Para compilar o Selection Sort:
gcc src/selection.c -o selection_test
```

# 2. Execução

Execute o binário gerado. O programa exibirá um menu interativo para seleção do tamanho do vetor:

`./quicktest`

---

## 📈 Resumo dos Resultados

Os experimentos práticos comprovaram com clareza a diferença entre os algoritmos de complexidade quadrática $\mathcal{O}(n^2)$ e logarítmica $\mathcal{O}(n \log n)$:
1. Escalabilidade: Para vetores acentuadamente grandes ($n \ge 50.000$), algoritmos como Insertion e Selection tornam-se inviáveis na prática devido ao crescimento quadrático das comparações.
2. Eficiência de Divisão e Conquista: O Quick Sort e o Merge Sort mantiveram tempos de execução extremamente baixos mesmo no patamar de 300.000 elementos.
3. Uso de Memória vs Desempenho: O Heap Sort destacou-se por aliar complexidade $\mathcal{O}(n \log n)$ garantida no pior caso com ordenação in-place (sem uso de memória auxiliar significativa).

---

## ✒️ Autor

Desenvolvido por Leonardo Milanez da Cunha Prado 📍 Ciência da Computação


## 📁 Estrutura do Repositório

```text
.
├── src/
│   ├── insertion.c         # Implementação do Insertion Sort + contadores
│   ├── selection.c         # Implementação do Selection Sort + contadores
│   ├── merge.c             # Implementação do Merge Sort + contadores
│   ├── quick.c             # Implementação do Quick Sort + contadores
│   └── heap.c              # Implementação do Heap Sort + contadores
├── doc/
│   └── relatorio_analise.docx # Relatório detalhado com tabelas e gráficos
└── README.md
