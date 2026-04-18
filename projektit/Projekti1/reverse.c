/*opsikelina: Nardos Solomon Hagos
Opiskleija numero: 001941294
projetki: revevers*/

//inspo: https://www.wscubetech.com/resources/c-programming/programs/reverse-number
//inspo: https://www.geeksforgeeks.org/c/reverse-string-in-c/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    FILE *input = NULL;
    FILE *output = stdout;

    // Tarkistetaan argumenttien määrä ja avataan tiedostot
    if (argc == 1) {
        input = stdin;
    } else if (argc == 2) {
        // Tarkistetaan argumenttien määrä ja avataan tiedostot
        input = fopen(argv[1], "r");
        if (!input) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    } else if (argc == 3) {
        // Kaksi argumenttia: luetaan tiedostosta, kirjoitetaan tiedostoon
        // Tarkistetaan ettei input ja output ole sama tiedosto
        if (strcmp(argv[1], argv[2]) == 0) {
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }
        input = fopen(argv[1], "r");
        if (!input) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
        output = fopen(argv[2], "w");
        if (!output) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            fclose(input);
            exit(1);
        }
    } else {
        // Liian monta argumenttia
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    // Rivien luku ja tallennus dynaamiseen taulukkoon
    // Taulukon koko tuplataan aina kun se täyttyy (capacity)
    char **lines = NULL;
    size_t count = 0, capacity = 0;
    char *line = NULL;
    size_t len = 0;

    while (getline(&line, &len, input) != -1) {

        // Jos taulukko on täynnä, tuplataan kapasiteetti
        if (count == capacity) {
            capacity = capacity == 0 ? 10 : capacity * 2;
            char **temp = realloc(lines, capacity * sizeof(char *));
            if (!temp) {
                fprintf(stderr, "malloc failed\n");
                exit(1);
            }
            lines = temp;
        }

        // Varataan muisti riville ja kopioidaan se taulukkoon
        lines[count] = malloc(strlen(line) + 1);
        if (!lines[count]) {
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }

        strcpy(lines[count], line);
        count++;
    }

    // Vapautetaan getlinen käyttämä puskuri ja suljetaan tiedosto
    free(line);
    if (input != stdin) fclose(input);

    // Tulostus käänteisesti
    for (ssize_t i = count - 1; i >= 0; i--) {
        fprintf(output, "%s", lines[i]);
        // Jos riviltä puuttuu rivinvaihto, lisätään se
        if (lines[i][strlen(lines[i]) - 1] != '\n') {
        fprintf(output, "\n");
    }
        free(lines[i]);
    }
    free(lines);

    if (output != stdout) fclose(output);

    return 0;
}
