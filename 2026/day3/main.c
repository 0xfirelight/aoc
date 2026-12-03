#include <stdio.h>

#define INPUT_FILE "test_input"

#define GRID_SIZE 5

static char grid[GRID_SIZE][GRID_SIZE];

void poplate_grid(FILE * fp);

void print_grid();

int count_squares();

int main() {
    FILE * fp = fopen(INPUT_FILE, "r");

    poplate_grid(fp);

    int total_squares = count_squares();
    printf("total square count %d\n", total_squares);
}


void poplate_grid(FILE * fp) {
    char c;
    int row = 0;
    int col = 0;
    while ((c = getc(fp)) != EOF) {
        if (c == '\n') {
            row++;
            col = 0;
            continue;
        }
        grid[row][col++] = c;
    }

}

void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int count_squares() {
    int square_count = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            char c = grid[i][j];
            if (c != '#') continue;

            int offset = 1;
            while ((i + offset < GRID_SIZE) && (j + offset < GRID_SIZE)) {
                char diagonal_point = grid[i+offset][j+offset];

                if (diagonal_point != '#') {
                    offset++;
                    continue;
                }

                // check other directions
                if (grid[i+offset][j] == '#' && grid[i][j+offset] == '#') {
                    square_count++;
                }
                offset++; // NB: could be both square and diagonal?
            }
        }
    }

    return square_count;
}
