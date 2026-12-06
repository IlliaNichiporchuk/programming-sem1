#include <stdio.h>
#include <stdint.h>
#include <string.h>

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
    FILE *file = fopen(DB_FILE, "rb+");
    if (file == NULL) {
        printf("Error: cannot open %s.\n", DB_FILE);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long count = ftell(file) / (long)sizeof(Machine);

    long index;
    printf("Records: %ld. Enter index to modify: ", count);
    if (scanf("%ld", &index) != 1 || index < 0 || index >= count) {
        printf("Error: index out of range.\n");
        fclose(file);
        return 1;
    }

    long offset = index * (long)sizeof(Machine);
    Machine m;
    fseek(file, offset, SEEK_SET);
    if (fread(&m, sizeof(Machine), 1, file) != 1) {
        printf("Error: failed to read record.\n");
        fclose(file);
        return 1;
    }
    printf("Old: ID = %u, workshop = %s, speed = %.2f, hours = %.2f, TO = %u\n",
           (unsigned int)m.id, m.workshop, m.spindle_speed, m.hours,
           (unsigned int)m.maintenance_flag);

    unsigned int flag;
    memset(m.workshop, 0, NAME_LEN);
    printf("Enter new workshop, speed, hours, flag (0/1): ");
    if (scanf("%31s %f %f %u", m.workshop, &m.spindle_speed, &m.hours, &flag) != 4
        || m.hours < 0 || flag > 1) {
        printf("Error: invalid input.\n");
        fclose(file);
        return 1;
    }
    m.maintenance_flag = (uint8_t)flag;

    if (fseek(file, offset, SEEK_SET) != 0
        || fwrite(&m, sizeof(Machine), 1, file) != 1) {
        printf("Error: failed to write record.\n");
        fclose(file);
        return 1;
    }

    fclose(file);
    printf("Record %ld updated. Run task2 to verify.\n", index);
    return 0;
}