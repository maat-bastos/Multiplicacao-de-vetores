#include <stdio.h>
#include <stdlib.h>
#include<locale.h>


// Mateus Ostaszewski Bastos RA:240419922
// Função de soma
int soma(int a, int b) {
    return a + b;
}

// Função de multiplicação
int multiplica(int a, int b) {
    return a * b;
}

// Função para ler matriz do arquivo
int lerMatriz(FILE *arquivo, int matriz[100][100], int *n) {
    int i = 0, j = 0;
    char linha[256];
    int temp[100][100];
    int colunas = -1;

    while (fgets(linha, sizeof(linha), arquivo)) {
        // Se linha em branco, parar
        if (linha[0] == '\n' || linha[0] == '\r') break;

        j = 0;
        char *ptr = linha;
        while (sscanf(ptr, "%d", &temp[i][j]) == 1) {
            while (*ptr != ' ' && *ptr != '\t' && *ptr != '\0') ptr++;
            while (*ptr == ' ' || *ptr == '\t') ptr++;
            j++;
        }

        if (colunas == -1) colunas = j;
        else if (j != colunas) return 0; // matriz inválida

        i++;
    }

    if (i != colunas) return 0; // não é quadrada

    *n = i;
    for (int r = 0; r < i; r++)
        for (int c = 0; c < colunas; c++)
            matriz[r][c] = temp[r][c];

    return 1;
}

// Função para mostrar matriz
void mostrarMatriz(int matriz[100][100], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%4d ", matriz[i][j]);
        }
        printf("\n");
    }
}

// Função para multiplicar matrizes usando soma() e multiplica()
void multiplicarMatrizes(int A[100][100], int B[100][100], int C[100][100], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int somaParcial = 0;
            printf("C[%d][%d] = ", i, j);
            for (int k = 0; k < n; k++) {
                int prod = multiplica(A[i][k], B[k][j]);
                somaParcial = soma(somaParcial, prod);
                printf("(%d*%d)%s", A[i][k], B[k][j], (k < n - 1) ? " + " : "");
            }
            C[i][j] = somaParcial;
            printf(" = %d\n", C[i][j]);
        }
    }
}

int main() {
		setlocale(LC_ALL,"Portuguese");

	
    FILE *arquivo = fopen("matriz.txt", "r");
    if (!arquivo) {
        printf("Erro ao abrir arquivo.\n");
        return 1;
    }

    int A[100][100], B[100][100], C[100][100];
    int n1, n2;

    if (!lerMatriz(arquivo, A, &n1)) {
        printf("Erro: primeira matriz inválida ou não é quadrada.\n");
        return 1;
    }
    if (!lerMatriz(arquivo, B, &n2)) {
        printf("Erro: segunda matriz inválida ou não é quadrada.\n");
        return 1;
    }
    fclose(arquivo);

    if (n1 != n2) {
        printf("Erro: matrizes de tamanhos diferentes.\n");
        return 1;
    }

    printf("Matriz A:\n");
    mostrarMatriz(A, n1);
    printf("\nMatriz B:\n");
    mostrarMatriz(B, n2);
    printf("\nPasso a passo da multiplicação:\n");
    multiplicarMatrizes(A, B, C, n1);

    printf("\nMatriz Resultante (C = A x B):\n");
    mostrarMatriz(C, n1);

    return 0;
}

