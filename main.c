#include <stdio.h>
#include <string.h>
#include "preprocessor.h"

int main(int argc, char *argv[])
{
    char output_name[256];
    size_t length;

    if (argc != 2) {
        fprintf(stderr, "Usage: ./mypreprocessor inputfile.c\n");
        return 1;
    }

    snprintf(output_name, sizeof(output_name), "%s", argv[1]);
    length = strlen(output_name);

    /* Remove .c, if it is present. */
    if (length >= 2 && strcmp(output_name + length - 2, ".c") == 0) {
        output_name[length - 2] = '\0';
    }

    if (strlen(output_name) + 2 < sizeof(output_name)) {
        strcat(output_name, ".i");
    } else {
        fprintf(stderr, "Output filename is too long.\n");
        return 1;
    }

    FILE *fp = fopen(output_name, "w");
    if (fp == NULL) {
        fprintf(stderr, "Cannot create output file: %s\n", output_name);
        return 1;
    }

    process_file(argv[1], fp);

    fclose(fp);
    printf("Preprocessing completed. Output: %s\n", output_name);

    return 0;
}
