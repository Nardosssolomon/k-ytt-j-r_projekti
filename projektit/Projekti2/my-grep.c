/*Opiskelija: Nardos Solomon Hagos
Opiskelijanumero: 001941294
Projekti: my-grep*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//inspo:https://en.cppreference.com/w/c/io/fgets
//inspo:https://en.cppreference.com/w/c/io/fopen
//inspo:https://en.cppreference.com/w/c/io/fclose
//inspo:https://man7.org/linux/man-pages/man3/strstr.3.html 

int main(int argc, char *argv[]) {

    if (argc < 2) {
        fprintf(stderr,"my-grep: cannot open file\n");
        exit(1);
    }

    char *search = argv[1];

    if (argc == 2) {

        char *line = NULL;
        size_t len = 0;
        
        char **lines = NULL;
        size_t count = 0;
        size_t capacity = 0;

       while (getline(&line, &len, stdin) != -1) {
            if (count == capacity) {
                capacity = capacity == 0 ? 10 : capacity * 2;
                char **temp = realloc(lines, capacity * sizeof(char *));
                if (!temp) {
                    fprintf(stderr, "malloc failed\n");
                    exit(1);
                }
                lines = temp;
            }
            lines[count] = malloc(strlen(line) + 1);
            strcpy(lines[count], line);
            count++;
        }
        free(line);
        printf("\n");

        // Nyt kaikki rivit luettu, käydään läpi ja tulostetaan vain osumat
        for (size_t i = 0; i < count; i++) {
            if (strstr(lines[i], search)) {
                printf("%s", lines[i]);
            }
            free(lines[i]);
        }
        free(lines);
        return 0;
    }

    for (int i = 2; i < argc; i++) {

        FILE *fp = fopen(argv[i], "r");

        if (fp == NULL) {
            fprintf(stderr, "my-grep: cannot open file\n");
            exit(1);
        }

        char *line = NULL;
        size_t len = 0;

        while (getline(&line, &len, fp) != -1) {
            if (strstr(line, search) != NULL) {
                printf("%s", line);
            }
        }

        free(line);
        fclose(fp);
    }

    return 0;
}