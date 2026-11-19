#include <stdio.h>
#include <stdlib.h>

#define INITIAL_CAPACITY 1
#define GROWTH_STEP 1
#define STOP_VALUE 100

int main(void) {
    size_t capacity = INITIAL_CAPACITY;
    size_t count = 0;

    int *data = malloc(capacity * sizeof(int));
    if (data == NULL) {
        printf("Error: not enough memory (RAM deficit).\n");
        return 1;
    }

    printf("Enter integers (%d to stop):\n", STOP_VALUE);

    while (1) {
        int value;
        if (scanf("%d", &value) != 1) {
            printf("Error: input must be an integer.\n");
            free(data);
            data = NULL;
            return 1;
        }
        if (value == STOP_VALUE) {
            break;
        }

        // Буфер заповнений: розширюємо через тимчасовий покажчик
        if (count == capacity) {
            size_t new_capacity = capacity + GROWTH_STEP;
            int *temp = realloc(data, new_capacity * sizeof(int));
            if (temp == NULL) {
                printf("Error: realloc failed, not enough memory.\n");
                free(data);  // звільняємо старий буфер, щоб не було витоку
                data = NULL;
                return 1;
            }
            data = temp;  // оновлюємо основний покажчик лише після успіху
            capacity = new_capacity;
            printf("(buffer grown to %zu)\n", capacity);
        }

        data[count] = value;
        count++;
    }

    printf("\nElements stored: %zu\n", count);
    for (size_t i = 0; i < count; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    free(data);
    data = NULL;

    return 0;
}