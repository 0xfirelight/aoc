#include <stdio.h>

#define INPUT_FILE "input"

#define MAX_PROGRAM_SIZE 1024

#define WAYPOINTS_SIZE 6

typedef struct {
    char key;
    int count;
} Instruction;


static Instruction instructions[WAYPOINTS_SIZE];

static char priority_list[WAYPOINTS_SIZE] = {'r', 'v', 'b', 'g', 'y', 'o'};

static char waypoints[WAYPOINTS_SIZE] = {'r', 'o', 'y', 'g', 'b', 'v'};


void write_program(FILE *fp, char program[MAX_PROGRAM_SIZE]);

void optimize_program(char program[MAX_PROGRAM_SIZE]);

int get_instruction_index(char instruction);

int get_total_distance(char program[MAX_PROGRAM_SIZE]);

int get_distance(int * position, char target);


int main() {
    FILE * fp = fopen(INPUT_FILE, "r");

    if (!fp) {
        printf("could not open file: %s\n", INPUT_FILE);
        return 1;
    }

    char program[MAX_PROGRAM_SIZE] = {0};
    write_program(fp, program);

    optimize_program(program);

    int total_distance = get_total_distance(program);
    printf("total_distance is %d\n", total_distance);
}


void optimize_program(char program[MAX_PROGRAM_SIZE]) {
    for (int i = 0; i < WAYPOINTS_SIZE; i++) {
        instructions[i].key = priority_list[i];
        instructions[i].count = 0;
    }

    for (int i = 0; i < MAX_PROGRAM_SIZE; i++) {
        if (!program[i]) continue;

        int idx = get_instruction_index(program[i]);
        if (idx < 0) {
            printf("got uknown index for instruction %c\n", program[i]);
            return;
        }

        instructions[idx].count++;
    }

    int i = 0;
    for (int j = 0; j < WAYPOINTS_SIZE; j++) {
        for (int k = 0; k < instructions[j].count; k++) {
            program[i++] = instructions[j].key;
        }
    }
}

int get_instruction_index(char instruction) {
    switch (instruction) {
        case 'r': return 0;
        case 'v': return 1;
        case 'b': return 2;
        case 'g': return 3;
        case 'y': return 4;
        case 'o': return 5;
        default: return -1;
    }
}

void write_program(FILE * fp, char program[MAX_PROGRAM_SIZE]) {
    char c;
    int i = 0;
    while ((c = getc(fp)) != EOF) {
        if (c == '\n' || c == ' ') continue;
        program[i++] = c;
    }
}

int get_total_distance(char program[MAX_PROGRAM_SIZE]) {
    int total_distance = 0;
    int position = 0;

    for (int i = 0; i < MAX_PROGRAM_SIZE; i++) {
        if (program[i] == 0) continue;
        total_distance += get_distance(&position, program[i]);
    }

    return total_distance;
}

int get_distance(int * position, char target) {
    int distance = 0;

    do {
        *position = *position + 1;
        distance++;

        if (*position >= WAYPOINTS_SIZE)
            *position = 0;

    } while (*position < WAYPOINTS_SIZE && waypoints[*position] != target) ;

    return distance;
}
