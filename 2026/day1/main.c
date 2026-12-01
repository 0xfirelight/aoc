#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define INPUT_FILE "input"
#define INPUT_LIMIT 2048
#define ID_SIZE 3
#define ID_STRING_SIZE ID_SIZE + 1


void populate_ids(FILE * fp, char ids[][ID_STRING_SIZE]);

void count_ids(char ids[][ID_STRING_SIZE], int counter[INPUT_LIMIT][2]);

void quicksort(int arr[][2], int size);

int atoi(char * string);

int main() {
    FILE * fp = fopen(INPUT_FILE, "r");
    char ids[INPUT_LIMIT][ID_STRING_SIZE] = {0};

    populate_ids(fp, ids);
    fclose(fp);

    int counter[INPUT_LIMIT][2] = {0};
    count_ids(ids, counter);

    quicksort(counter, INPUT_LIMIT);

    int product = 1;
    // skipping the first one, it's 0
    for (int i = 1; i <= 3; i++) {
        product *= counter[i][0];
    }

    printf("product %d\n", product);
}


void populate_ids(FILE * fp, char ids[][ID_STRING_SIZE]) {
    char id[ID_SIZE] = {0};
    int character;
    int i = 0;
    int j = 0;
    while ((character = getc(fp)) != EOF) {
        if (character == '\n') {
            id[j] = '\0';
            j = 0;
            strncpy(ids[i++], id, ID_STRING_SIZE);
            continue;
        }
        id[j++] = character;
    }
}

void count_ids(char ids[][ID_STRING_SIZE], int counter[INPUT_LIMIT][2]) {
    for (int i = 0; i < INPUT_LIMIT; i++) {
        int id = atoi(ids[i]);
        int tuple[2] = {id, 1};
        int empty = 1;
        for (int j = 0; j < 2; j++) {
            if (counter[id][j] != 0)
                empty = 0;
        }
        if (empty) {
            counter[id][0] = id;
            counter[id][1] = 1;
        } else {
            counter[id][1]++;
        }
    }
}

// implementation from The C Programing Language: Second Edition
int atoi(char * string) {
    int i, n, sign;

    for (i = 0; isspace(string[i]); i++)
        ;

    sign = string[i] == '-' ? -1 : 1;
    if (string[i] == '-' || string[i] == '+')
        i++;

    for (n = 0; isdigit(string[i]); i++)
        n = n * 10  + (string[i] - '0');

    return sign * n;
}

int _partition(int arr[][2], int start, int end) {
    int pivot[2];
    size_t p_size = sizeof(pivot);
    memcpy(pivot, arr[end], p_size);

    int lp = start;
    for (int i = start; i < end; i++) {
        // pt1: arr[i][1] > pivot[1]
        // pt2:
        if (arr[i][1] < pivot[1] && arr[i][1] != 0) {
            int tmp[2] = {0};
            memcpy(tmp, arr[lp], p_size);
            memcpy(arr[lp], arr[i], p_size);
            memcpy(arr[i], tmp, p_size);
            lp++;
        }
    }

    memcpy(arr[end], arr[lp], p_size);
    memcpy(arr[lp], pivot, p_size);

    return lp;
}

void _quicksort(int arr[][2], int start, int end) {
    if (end - start + 1 <= 1) {
        return;
    }

    int p = _partition(arr, start, end);

    _quicksort(arr, start, p - 1);
    _quicksort(arr, p + 1, end);
}

void quicksort(int arr[][2], int size) {
    _quicksort(arr, 0, size - 1);
}
