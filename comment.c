#include <stdio.h>
#include <string.h>
#include "preprocessor.h"

void remove_comments(char line[])
{
    static int inside_comment = 0;
    int inside_string = 0;
    int inside_char = 0;
    int i = 0, j = 0;

    while (line[i] != '\0') {
        if (inside_comment) {
            if (line[i] == '*' && line[i + 1] == '/') {
                inside_comment = 0;
                i += 2;
            } else {
                i++;
            }
        } else if (inside_string) {
            line[j++] = line[i];
            if (line[i] == '\\' && line[i + 1] != '\0') {
                line[j++] = line[++i];
                i++;
            } else if (line[i] == '"') {
                inside_string = 0;
                i++;
            } else {
                i++;
            }
        } else if (inside_char) {
            line[j++] = line[i];
            if (line[i] == '\\' && line[i + 1] != '\0') {
                line[j++] = line[++i];
                i++;
            } else if (line[i] == '\'') {
                inside_char = 0;
                i++;
            } else {
                i++;
            }
        } else if (line[i] == '"') {
            inside_string = 1;
            line[j++] = line[i++];
        } else if (line[i] == '\'') {
            inside_char = 1;
            line[j++] = line[i++];
        } else if (line[i] == '/' && line[i + 1] == '*') {
            inside_comment = 1;
            i += 2;
        } else if (line[i] == '/' && line[i + 1] == '/') {
            break;
        } else {
            line[j++] = line[i++];
        }
    }

    line[j] = '\0';
}
