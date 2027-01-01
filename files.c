#include <stdio.h>
#include <string.h>
#include "preprocessor.h"

void handle_include(const char line[], FILE *output)
{
    const char *p = line;
    char header_name[256];
    char path[512];
    FILE *fs = NULL;
    int ch;

    while (*p == ' ' || *p == '\t') p++;
    if (strncmp(p, "#include", 8) != 0)
        return;
    p += 8;
    while (*p == ' ' || *p == '\t') p++;

    if (*p == '<') {
        p++;
        size_t i = 0;
        while (*p && *p != '>' && i < sizeof(header_name) - 1) {
            header_name[i++] = *p++;
        }
        header_name[i] = '\0';
        if (*p != '>') return;

        snprintf(path, sizeof(path), "/usr/include/%s", header_name);
        fs = fopen(path, "r");
        if (!fs) {
            fprintf(stderr, "Warning: system header not found: %s\n", header_name);
            fprintf(output, "%s\n", line);
            return;
        }
    } else if (*p == '"') {
        p++;
        size_t i = 0;
        while (*p && *p != '"' && i < sizeof(header_name) - 1) {
            header_name[i++] = *p++;
        }
        header_name[i] = '\0';
        if (*p != '"') return;

        fs = fopen(header_name, "r");
        if (!fs) {
            snprintf(path, sizeof(path), "/usr/include/%s", header_name);
            fs = fopen(path, "r");
        }
        if (!fs) {
            fprintf(stderr, "Warning: local header not found: %s\n", header_name);
            fprintf(output, "%s\n", line);
            return;
        }
    } else {
        return;
    }

    while ((ch = fgetc(fs)) != EOF) {
        fputc(ch, output);
    }
    fputc('\n', output);
    fclose(fs);
}
