#include <stdio.h>
#include <stdint.h>

#define NAME_LEN 32
#define DB_FILE "database.bin"

typedef struct {
    float spindle_speed;
    float hours;
    uint32_t id;
    char workshop[NAME_LEN];
    uint8_t maintenance_flag;
} Machine;

int main(void) {
    static const Machine machines[] = {
        {12000.0f, 1250.5f, 1001, "Workshop A", 1},
        {8000.0f, 450.0f, 1002, "Workshop A", 0},
        {15000.0f, 1800.0f, 1003, "Workshop B", 1},
        {9500.0f, 1100.0f, 1004, "Workshop B", 0},
        {11000.0f, 980.0f, 1005, "Workshop C", 1},
        {7000.0f, 2100.75f, 1006, "Workshop C", 1},
        {13500.0f, 300.0f, 1007, "Workshop D", 0}
    };
    const size_t count = sizeof(machines) / sizeof(machines[0]);

    printf("sizeof(Machine) = %zu bytes\n", sizeof(Machine));

    FILE *file = fopen(DB_FILE, "wb");
    if (file == NULL) {
        printf("Error: cannot open %s.\n", DB_FILE);
        return 1;
    }

    size_t written = fwrite(machines, sizeof(Machine), count, file);
    fclose(file);
    if (written != count) {
        printf("Error: written %zu of %zu records.\n", written, count);
        return 1;
    }

    printf("Written %zu of %zu records to %s\n", written, count, DB_FILE);
    return 0;
}