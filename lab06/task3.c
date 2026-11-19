#include <stdio.h>
#include <stdlib.h>

// Звільнення всієї структури; безпечне і для частково виділеної пам'яті
static void free_all(int **readings, int *lengths, int sensor_count) {
    for (int i = 0; i < sensor_count; i++) {
        free(readings[i]);
        readings[i] = NULL;
    }
    free(readings);
    free(lengths);
}

int main(void) {
    int sensor_count;

    printf("Enter number of sensors: ");
    if (scanf("%d", &sensor_count) != 1 || sensor_count <= 0) {
        printf("Error: number of sensors must be positive.\n");
        return 1;
    }

    // Масив покажчиків на буфери сенсорів і масив довжин
    int **readings = calloc((size_t)sensor_count, sizeof(int *));
    int *lengths = calloc((size_t)sensor_count, sizeof(int));
    if (readings == NULL || lengths == NULL) {
        printf("Error: not enough memory.\n");
        free(readings);
        free(lengths);
        return 1;
    }

    for (int i = 0; i < sensor_count; i++) {
        printf("Number of measurements for sensor %d: ", i + 1);
        if (scanf("%d", &lengths[i]) != 1 || lengths[i] <= 0) {
            printf("Error: length must be positive.\n");
            free_all(readings, lengths, sensor_count);
            return 1;
        }

        readings[i] = malloc((size_t)lengths[i] * sizeof(int));
        if (readings[i] == NULL) {
            printf("Error: not enough memory.\n");
            free_all(readings, lengths, sensor_count);
            return 1;
        }

        // Тестові вимірювання: детермінована формула
        for (int j = 0; j < lengths[i]; j++) {
            readings[i][j] = (i + 1) * 10 + j;
        }
    }

    printf("\nSensor data:\n");
    for (int i = 0; i < sensor_count; i++) {
        long sum = 0;
        printf("Sensor %d:", i + 1);
        for (int j = 0; j < lengths[i]; j++) {
            printf(" %d", readings[i][j]);
            sum += readings[i][j];
        }
        printf("  (average = %.2f)\n", (double)sum / lengths[i]);
    }

    // Повне очищення: спочатку буфери, потім масиви-контейнери
    for (int i = 0; i < sensor_count; i++) {
        free(readings[i]);
        readings[i] = NULL;
    }
    free(readings);
    readings = NULL;
    free(lengths);
    lengths = NULL;

    return 0;
}