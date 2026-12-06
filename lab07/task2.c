#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define NAME_LEN 32
#define DB_FILE "database.bin"
#define HOURS_LIMIT 1000.0f

typedef struct {
    float spindle_speed;
    float hours;
    uint32_t id;
    char workshop[NAME_LEN];
    uint8_t maintenance_flag;
} Machine;

int main(void) {
    FILE *file = fopen(DB_FILE, "rb");
    if (file == NULL) {
        printf("Error: cannot open %s.\n", DB_FILE);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    size_t count = size > 0 ? (size_t)size / sizeof(Machine) : 0;
    printf("File size: %ld bytes, records: %zu\n", size, count);

    Machine *machines = malloc(count * sizeof(Machine));
    rewind(file);
    if (count == 0 || machines == NULL
        || fread(machines, sizeof(Machine), count, file) != count) {
        printf("Error: cannot read database.\n");
        free(machines);
        fclose(file);
        return 1;
    }

    printf("\n%-6s %-12s %10s %10s %4s\n", "ID", "Workshop", "Speed", "Hours", "TO");
    printf("--------------------------------------------\n");

    size_t found = 0;
    for (size_t i = 0; i < count; i++) {
        if (machines[i].hours > HOURS_LIMIT && machines[i].maintenance_flag == 1) {
            printf("%-6u %-12s %10.2f %10.2f %4u\n",
                   (unsigned int)machines[i].id, machines[i].workshop,
                   machines[i].spindle_speed, machines[i].hours,
                   (unsigned int)machines[i].maintenance_flag);
            found++;
        }
    }
    printf("\nMachines needing maintenance (> %.0f h): %zu\n", HOURS_LIMIT, found);

    free(machines);
    machines = NULL;
    fclose(file);
    return 0;
}