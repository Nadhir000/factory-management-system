#include "save.h"
#include <stdio.h>

// External references to your variables in main.c
extern struct Robot {
    int Id;
    char name[50];
    enum { IDLE, WORKING, ERROR } status;
} robots[50];

extern int robot_index;
// Add other extern references as needed (tasks, queue, stack)

#define SAVE_FILE "factory_state.dat"
#define MAGIC_NUMBER 0xFA375201

void save_session() {
    FILE* file = fopen(SAVE_FILE, "wb");
    if (!file) {
        printf("Error: Could not create save file\n");
        return;
    }

    // 1. Write identifier
    unsigned int magic = MAGIC_NUMBER;
    fwrite(&magic, sizeof(unsigned int), 1, file);

    // 2. Save robots
    fwrite(&robot_index, sizeof(int), 1, file);
    fwrite(robots, sizeof(struct Robot), robot_index, file);

    // 3. Add other data here (tasks, queue, stack)

    fclose(file);
    printf("Factory state saved to %s\n", SAVE_FILE);
}

int load_session() {
    FILE* file = fopen(SAVE_FILE, "rb");
    if (!file) {
        printf("Error: No save file found\n");
        return 0;
    }

    // 1. Verify file
    unsigned int magic;
    fread(&magic, sizeof(unsigned int), 1, file);
    if (magic != MAGIC_NUMBER) {
        fclose(file);
        printf("Error: Invalid save file\n");
        return 0;
    }

    // 2. Load robots
    fread(&robot_index, sizeof(int), 1, file);
    fread(robots, sizeof(struct Robot), robot_index, file);

    // 3. Load other data here

    fclose(file);
    printf("Factory state loaded from %s\n", SAVE_FILE);
    return 1;
}