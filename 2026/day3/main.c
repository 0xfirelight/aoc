#include <stdio.h>

#define INPUT_FILE "input"

#define GRID_SIZE 142

#define MAX_TREES GRID_SIZE * GRID_SIZE

typedef struct {
    int row;
    int col;
} Tree;

static char grid[GRID_SIZE][GRID_SIZE];

static Tree trees[MAX_TREES];


void populate_grid(FILE * fp);

void populate_trees();

void print_grid();

void print_trees();

int count_squares_pt1();

int count_squares_pt2();

int euclidean_distance(Tree a, Tree b);

int abs(int x);

int power(int base, int n);


int main() {
    FILE * fp = fopen(INPUT_FILE, "r");

    populate_grid(fp);

    populate_trees();

    // print_trees();

    int total_squares = count_squares_pt2();
    printf("total square count %d\n", total_squares);
}


void populate_grid(FILE * fp) {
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

void populate_trees() {
    int i = 0;
    for (int row = 0; row < GRID_SIZE; row++) {
        for (int col = 0; col < GRID_SIZE; col++) {
            if (grid[row][col] == '#') {
                trees[i].row = row;
                trees[i].col = col;
                i++;
            }
        }
    }

    while (i < MAX_TREES) {
        trees[i].row = -1;
        trees[i].col = -1;
        i++;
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

void print_trees() {
    for (int i = 0; i < MAX_TREES; i++) {
        if (trees[i].row == -1) continue;
        printf("tree at location row: %d, col: %d\n", trees[i].row, trees[i].col);
    }
}

int count_squares_pt1() {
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

                offset++;
            }
        }
    }

    return square_count;
}

int count_squares_pt2() {
    int total_squares = 0;
    for (int i = 0; i < MAX_TREES; i++) {
        Tree tree = trees[i];
        if (trees[i].row == -1) continue;

        for (int j = i+1; j < MAX_TREES; j++) {
            Tree second_tree = trees[j];
            if (second_tree.row == -1) continue;

            int distance_to_first = euclidean_distance(second_tree, tree);

            for (int k = j+1; k < MAX_TREES; k++) {
                Tree third_tree = trees[k];
                if (third_tree.row == -1) continue;

                int distance_third_to_first = euclidean_distance(third_tree, tree);
                if (distance_third_to_first == distance_to_first) {
                    for (int l = k+1; l < MAX_TREES; l++) {
                        Tree fourth_tree = trees[l];
                        if (fourth_tree.row == -1) continue;

                        int distance_third_to_second = euclidean_distance(third_tree, second_tree);
                        int distance_fourth_to_third = euclidean_distance(fourth_tree, third_tree);
                        int distance_fourth_to_second = euclidean_distance(fourth_tree, second_tree);
                        int distance_fourth_to_first = euclidean_distance(fourth_tree, tree);

                        if (distance_fourth_to_second == distance_fourth_to_third
                            && distance_fourth_to_first == 2 * distance_to_first
                            && distance_third_to_second == 2 * distance_to_first
                        )
                            total_squares++;
                    }
                }
            }
        }
    }

    return total_squares;
}

int abs(int x) {
    return x >= 0  ? x : -x;
}

int power(int base, int n) {
    int p;

    for (p = 1; n > 0; n--)
        p = base * p;

    return p;
}

int manhattan_distance(Tree a, Tree b) {
    return abs(b.row - a.row) + abs(b.col - a.col);
}

int euclidean_distance(Tree a, Tree b) {
    return power(b.row - a.row, 2) + power(b.col - a.col, 2);
}
