/*Opiskelija: Nardos Solomon Hagos
Opiskelijanumero: 001941294
Projekti: my-unzip*/
#include <stdio.h>
#include <stdlib.h>

//inspo:https://en.cppreference.com/w/c/io/fopen
//inspo:https://en.cppreference.com/w/c/io/fclose

int main(int argc, char *argv[]) {

    if (argc < 2) {
        fprintf(stderr, "my-unzip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++) {

        FILE *fp = fopen(argv[i], "rb");

        if (fp == NULL) {
            fprintf(stderr, "my-unzip: cannot open file\n");
            exit(1);
        }

        int count;
        char c;

        while (fread(&count, sizeof(int), 1, fp) == 1) {

            if(fread(&c, sizeof(char), 1, fp)!= 1){
                break;
            };

            for (int j = 0; j < count; j++) {
                printf("%c", c);
            }
        }

        fclose(fp);
    }

    return 0;
}