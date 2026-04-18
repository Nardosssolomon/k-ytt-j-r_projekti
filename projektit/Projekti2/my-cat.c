/*Opiskelija: Nardos Solomon Hagos
Opiskelijanumero: 001941294
Projekti: my-cat*/
#include <stdio.h>
#include <stdlib.h>

//inspo:https://en.cppreference.com/w/c/io/fgets
//inspo:https://en.cppreference.com/w/c/io/fopen
//inspo:https://en.cppreference.com/w/c/io/fclose

// Funktio tiedoston tulostamiseen
void print_file(char *filename) {
    FILE *fp = fopen(filename, "r");

    if (fp == NULL) {
        fprintf(stderr, "error: cannot open file\n");
        exit(1);
    }

    char buffer[4096];

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s\n", buffer);
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {

    // Jos ei tiedostoja → exit 0
    if (argc == 1) {
        return 0;
    }

    // Käydään kaikki tiedostot läpi
    for (int i = 1; i < argc; i++) {
        print_file(argv[i]);
    }

    return 0;
}