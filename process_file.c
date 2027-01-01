#include <stdio.h>
#include <string.h>
#include "preprocessor.h"

void process_file(const char input_name[], FILE *output)
{
    FILE *in = fopen(input_name, "r");
    char line[MAX_LINE];

    if (!in) {
        fprintf(stderr, "Cannot open input file: %s\n", input_name);
        return;
    }

    while (fgets(line, sizeof(line), in) != NULL) {
        remove_comments(line);

        const char *p = line;
        while (*p == ' ' || *p == '\t') p++;

        if (strncmp(p, "#include", 8) == 0) {
            handle_include(p, output);
            continue;
        }
        if (strncmp(p, "#define", 7) == 0) {
            add_macro(p);
            continue;
        }

        replace_macros(line);
        fputs(line, output);
        if (line[0] != '\0' && line[strlen(line) - 1] != '\n') {
            fputc('\n', output);
        }
    }

    fclose(in);
}
