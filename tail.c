// tail.c
// Řešení IJC-DU1, příklad a), 3.3.2024
// Autor: Mikuláš Lešiga, FIT
// Přeloženo: gcc 10.2
// ...popis příkladu - poznámky, omezení, atd
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#define MAX_LINE_LENGTH 2047
#define MAX_ARGS 4
typedef struct {
    char **lines;
    unsigned capacity;
    unsigned head;
    unsigned tail;
    unsigned size;
} CircularBuffer;

bool isNumber(char number[])
{
    int i = 0;

    //checking for negative numbers
    if (number[0] == '-') i = 1;
    for (; number[i] != 0; i++)
    {
        //if (number[i] > '9' || number[i] < '0')
        if (!isdigit(number[i]))
            return false;
    }
    return true;
}
char *my_strdup(const char *str) {
    size_t len = strlen(str) + 1;
    char *dup = malloc(len);
    if (dup != NULL) {
        strcpy(dup, str);
    }
    return dup;
}

CircularBuffer *cbuf_create(unsigned n) {
    CircularBuffer *cb = (CircularBuffer *)malloc(sizeof(CircularBuffer));
    if (cb == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for circular buffer\n");
        exit(1);
    }
    cb->lines = (char **)malloc(n * sizeof(char *));
    if (cb->lines == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for buffer lines\n");
        exit(1);
    }
    cb->capacity = n;
    cb->head = 0;
    cb->tail = 0;
    cb->size = 0;
    return cb;
}

void cbuf_put(CircularBuffer *cb, const char *line) {
    // Allocate memory for the new line
    char *new_line = my_strdup(line);
    if (new_line == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for line\n");
        exit(1);
    }
    // If the circular buffer is full, free memory for the oldest line
    if (cb->size == cb->capacity) {
        free(cb->lines[cb->tail]);
        cb->tail = (cb->tail + 1) % cb->capacity;
    } else {
        cb->size++;
    }
    // Copy the new line into the circular buffer
    cb->lines[cb->head] = new_line;
    cb->head = (cb->head + 1) % cb->capacity;
}

char *cbuf_get(CircularBuffer *cb) {
    if (cb->size == 0) {
        return NULL;
    }
    char *line = cb->lines[cb->tail];
    cb->tail = (cb->tail + 1) % cb->capacity;
    cb->size--;
    return line;
}

void cbuf_free(CircularBuffer *cb) {
    // Free all allocated memory
    while (cb->size > 0) {
        free(cb->lines[cb->tail]);
        cb->tail = (cb->tail + 1) % cb->capacity;
        cb->size--;
    }
    free(cb->lines);
    free(cb);
}

bool Parser(int argc, char **argv, int *n, FILE **file) {
    if (argc > MAX_ARGS)
    {
        fprintf(stderr, "Wrong number of arguments\n");
        return false;
    }

    for (int i = 1; i < argc; i++)
    {
        if (!strcmp(argv[i], "-n"))
        {
            if (i + 1 == argc)
            {
                fprintf(stderr, "No argument after -n\n");
                return false;
            }
            char *endptr;
            *n = (int)strtol(argv[++i], &endptr, 10);
            if (*endptr != '\0')
            {
                fprintf(stderr, "Wrong argument after -n\n");
                return false;
            }
            if (*n < 0)
                return false;
        }
        else
        {
            *file = fopen(argv[i], "r");

            if (*file == NULL)
            {
                fprintf(stderr, "Error opening file\n");
                return false;
            }
        }
    }

    return true;
}

int main(int argc, char *argv[]) {
    int N = 10;
    FILE *file = stdin;
    if (!Parser(argc, argv, &N, &file)) {
        return 1;
    }
    if (N == 0) {
        return 0;
    }

    CircularBuffer *cb = cbuf_create(N);
    char line[MAX_LINE_LENGTH+3];
    int c;
    int ONLY_ONCE=1;
    while (fgets(line, MAX_LINE_LENGTH+3, file) != NULL) {
        if (strlen(line) >= MAX_LINE_LENGTH+1) {
        if (line[MAX_LINE_LENGTH + 1] != '\n') {
            line[MAX_LINE_LENGTH] = '\n';
            line[MAX_LINE_LENGTH+1] = '\0'; // Truncate the line
            while ((c = getchar()) != '\n' && c != EOF);
            
        }
        else {
            line[MAX_LINE_LENGTH] = '\n';
            line[MAX_LINE_LENGTH + 1] = '\0';
        }
            if (ONLY_ONCE) {
                 fprintf(stderr, "Error: Line too long, truncated\n");
                 ONLY_ONCE=0;
            }
        }
        cbuf_put(cb, line);
    }

    fclose(file);

    int num_lines = cb->size;
    if (N < num_lines) {
        num_lines = N;
    }

    for (int i = 0; i < num_lines; i++) {
        char *line = cbuf_get(cb);
        if (line != NULL) {
            printf("%s", line);
            free(line);
        }
    }
    cbuf_free(cb);
    return 0;
}
