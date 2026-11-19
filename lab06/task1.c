#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;

    printf("Enter array size N: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Error: N must be a positive integer.\n");
        return 1;
    }

    // Розмір блоку розраховується через sizeof
    double *arr = malloc((size_t)n * sizeof(double));
    if (arr == NULL) {
        printf("Error: not enough memory (RAM deficit).\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("arr[%d] = ", i);
        if (scanf("%lf", &arr[i]) != 1) {
            printf("Error: element must be a number.\n");
            free(arr);
            arr = NULL;
            return 1;
        }
    }

    double threshold;
    printf("Enter threshold: ");
    if (scanf("%lf", &threshold) != 1) {
        printf("Error: threshold must be a number.\n");
        free(arr);
        arr = NULL;
        return 1;
    }

    // Пошук індексу першого елемента, що перевищує поріг
    int found_index = -1;
    for (int i = 0; i < n; i++) {
        if (arr[i] > threshold) {
            found_index = i;
            break;
        }
    }

    if (found_index >= 0) {
        printf("First element above %.2f: arr[%d] = %.2f\n",
               threshold, found_index, arr[found_index]);
    } else {
        printf("No element exceeds %.2f.\n", threshold);
    }

    // Звільнення пам'яті та занулення покажчика
    free(arr);
    arr = NULL;

    return 0;
}