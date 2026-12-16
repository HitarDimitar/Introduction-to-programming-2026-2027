#include <stdio.h>
#include <stdlib.h>

/* Създава динамичен масив с n елемента, запълнен с нули.
   Връща NULL при невалиден размер или липса на памет. */
int* createArray(int n)
{
    if (n <= 0)
        return NULL;

    return calloc((size_t)n, sizeof(int));
}

/* Освобождава масива и занулява указателя в извикващата функция. */
void deleteArray(int** arr)
{
    if (arr == NULL)
        return;

    free(*arr);
    *arr = NULL;
}

/* Освобождава матрица с rows реда и занулява указателя. */
void deleteMatrix(int*** matrix, int rows)
{
    if (matrix == NULL || *matrix == NULL)
        return;

    for (int i = 0; i < rows; i++)
        free((*matrix)[i]);   /* първо всеки ред */

    free(*matrix);            /* после масива от указатели */
    *matrix = NULL;
}

/* Създава динамична матрица rows x cols, запълнена с нули.
   Връща NULL при невалиден размер или липса на памет. */
int** createMatrix(int rows, int cols)
{
    if (rows <= 0 || cols <= 0)
        return NULL;

    /* масив от указатели - по един за всеки ред */
    int** matrix = calloc((size_t)rows, sizeof(int*));
    if (matrix == NULL)
        return NULL;

    for (int i = 0; i < rows; i++) {
        matrix[i] = createArray(cols);
        if (matrix[i] == NULL) {
            /* освобождаваме вече заделените редове */
            deleteMatrix(&matrix, i);
            return NULL;
        }
    }

    return matrix;
}

void printArray(const int* arr, int n)
{
    for (int i = 0; i < n; i++)
        printf("%4d", arr[i]);
    printf("\n");
}

int main(void)
{
    int n, rows, cols;

    /* --- Масив --- */
    printf("Broi elementi na masiva: ");
    if (scanf("%d", &n) != 1) {
        printf("Nevaliden vhod!\n");
        return 1;
    }

    int* arr = createArray(n);
    if (arr == NULL) {
        printf("Masivat ne moje da bade suzdaden!\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
        arr[i] = i + 1;

    printf("Masiv:\n");
    printArray(arr, n);
    deleteArray(&arr);

    /* --- Матрица --- */
    printf("Redove i koloni na matricata: ");
    if (scanf("%d %d", &rows, &cols) != 2) {
        printf("Nevaliden vhod!\n");
        return 1;
    }

    int** matrix = createMatrix(rows, cols);
    if (matrix == NULL) {
        printf("Matricata ne moje da bade suzdadena!\n");
        return 1;
    }

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            matrix[i][j] = i * cols + j + 1;

    printf("Matrica:\n");
    for (int i = 0; i < rows; i++)
        printArray(matrix[i], cols);
    deleteMatrix(&matrix, rows);

    return 0;
}

