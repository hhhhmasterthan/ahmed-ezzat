#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024
#define MAX_VARS 200

typedef struct {
    char name[100];
    char value[500];
} Variable;

Variable vars[MAX_VARS];
int var_count = 0;

int find_var(const char *name) {
    for (int i = 0; i < var_count; i++) {
        if (strcmp(vars[i].name, name) == 0)
            return i;
    }
    return -1;
}

void set_var(const char *name, const char *value) {
    int i = find_var(name);

    if (i == -1) {
        if (var_count >= MAX_VARS) return;
        i = var_count++;
        snprintf(vars[i].name, sizeof(vars[i].name), "%s", name);
    }

    snprintf(vars[i].value, sizeof(vars[i].value), "%s", value);
}

void execute_line(char *line) {
    line[strcspn(line, "\r\n")] = '\0';

    while (*line == ' ' || *line == '\t') line++;

    if (*line == '\0' || *line == '#') return;

    if (strncmp(line, "say ", 4) == 0) {
        char *value = line + 4;

        if (value == '') {
            value++;
            char end = strrchr(value, '');
            if (end) *end = '\0';
            printf("%s\n", value);
        } else {
            int i = find_var(value);
            if (i >= 0)
                printf("%s\n", vars[i].value);
            else
                printf("%s\n", value);
        }
        return;
    }

    if (strncmp(line, "ask ", 4) == 0) {
        char *name = line + 4;
        char input[500];

        printf("%s: ", name);
        if (fgets(input, sizeof(input), stdin)) {
            input[strcspn(input, "\r\n")] = '\0';
            set_var(name, input);
        }
        return;
    }

    char *equal = strchr(line, '=');

    if (equal) {
        *equal = '\0';

        char *name = line;
        char *value = equal + 1;

        while (*name == ' ') name++;
        while (*value == ' ') value++;

        char *end = name + strlen(name) - 1;
        while (end >= name && *end == ' ') *end-- = '\0';

        if (value == '') {
            value++;
            char last = strrchr(value, '');
            if (last) *last = '\0';
            set_var(name, value);
        } else {
            int i = find_var(value);
            if (i >= 0)
                set_var(name, vars[i].value);
            else
                set_var(name, value);
        }
        return;
    }

    printf("Unknown command: %s\n", line);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Ahmed Ezzat Language v0.1 Alpha\n");
        printf("Usage: ya program.ya\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (!file) {
        perror("Cannot open file");
        return 1;
    }

    char line[MAX_LINE];

    while (fgets(line, sizeof(line), file)) {
        execute_line(line);
    }

    fclose(file);
    return 0;
}
