/*Opiskelija: Nardos Solomon Hagos
Opiskelijanumero: 001941294
Projekti: my-zip*/

#include <stdio.h>
#include <stdlib.h>

//inspo:https://en.wikipedia.org/wiki/Run-length_encoding
//inspo:https://man7.org/linux/man-pages/man3/fgetc.3.html


// Funktio: käsittelee yhden tiedoston
void compress_file(FILE *fp, int *count, char *prev) {
    int c;

    while ((c = fgetc(fp)) != EOF) {

        if (*count == 0) {
            *prev = c;
            *count = 1;
        }
        else if (c == *prev) {
            (*count)++;
        }
        else {
            fwrite(count, sizeof(int), 1, stdout);
            fwrite(prev, sizeof(char), 1, stdout);

            *prev = c;
            *count = 1;
        }
    }
}

int main(int argc, char *argv[]) {

    if (argc < 2) {
        fprintf(stderr, "my-zip: file1 [file2 ...]\n");
        exit(1);
    }

    int count = 0;
    char prev = 0;

    // Käydään kaikki tiedostot läpi
    for (int i = 1; i < argc; i++) {

        FILE *fp = fopen(argv[i], "rb");

        if (fp == NULL) {
            fprintf(stderr, "my-zip: cannot open file\n");
            exit(1);
        }

        compress_file(fp, &count, &prev);

        fclose(fp);
    }

    // viimeinen run
    if (count > 0) {
        fwrite(&count, sizeof(int), 1, stdout);
        fwrite(&prev, sizeof(char), 1, stdout);
    }

    return 0;
}