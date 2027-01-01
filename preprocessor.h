#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H

#include <stdio.h>

#define MAX_MACROS 50
#define MAX_LINE 4096

struct Macro {
    char name[50];
    char params[8][32];   /* up to 8 parameters for function-like macros */
    int param_count;      /* -1 for object-like macro, 0+ for function-like */
    char value[256];
};

extern struct Macro macros[MAX_MACROS];
extern int macro_count;

void remove_comments(char line[]);
void add_macro(const char line[]);
void replace_macros(char line[]);
void handle_include(const char line[], FILE *output);
void process_file(const char input_name[], FILE *output);

#endif
