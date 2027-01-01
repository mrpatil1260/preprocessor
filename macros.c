#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "preprocessor.h"

struct Macro macros[MAX_MACROS];
int macro_count = 0;

static int is_ident_start(char c)
{
    return isalpha((unsigned char)c) || c == '_';
}

static int is_ident_char(char c)
{
    return isalnum((unsigned char)c) || c == '_';
}

void add_macro(const char line[])
{
    const char *p = line;
    struct Macro m;
    int i = 0;

    if (macro_count >= MAX_MACROS)
        return;

    memset(&m, 0, sizeof(m));
    m.param_count = -1;

    while (*p == ' ' || *p == '\t') p++;
    if (strncmp(p, "#define", 7) != 0)
        return;
    p += 7;
    while (*p == ' ' || *p == '\t') p++;

    while (*p && is_ident_char(*p) && i < (int)sizeof(m.name) - 1) {
        m.name[i++] = *p++;
    }
    m.name[i] = '\0';
    if (m.name[0] == '\0')
        return;

    if (*p == '(') {
        m.param_count = 0;
        p++;
        while (*p && *p != ')') {
            char param[32];
            int pi = 0;
            while (*p == ' ' || *p == '\t') p++;
            while (*p && *p != ',' && *p != ')' && pi < (int)sizeof(param) - 1) {
                if (!isspace((unsigned char)*p))
                    param[pi++] = *p;
                p++;
            }
            param[pi] = '\0';
            if (param[0] != '\0' && m.param_count < 8) {
                strcpy(m.params[m.param_count++], param);
            }
            if (*p == ',') p++;
        }
        if (*p == ')') p++;
    }

    while (*p == ' ' || *p == '\t') p++;

    i = 0;
    while (*p && *p != '\n' && *p != '\r' && i < (int)sizeof(m.value) - 1) {
        m.value[i++] = *p++;
    }
    while (i > 0 && (m.value[i - 1] == ' ' || m.value[i - 1] == '\t')) {
        i--;
    }
    m.value[i] = '\0';

    macros[macro_count++] = m;
}

static void expand_body(const char *body, int param_count,
                        char params[][32], char args[][256],
                        char *out, size_t out_size)
{
    size_t oi = 0;
    size_t i = 0;

    while (body[i] != '\0' && oi < out_size - 1) {
        if (is_ident_start(body[i])) {
            char token[64];
            size_t ti = 0;
            int replaced = 0;

            while (body[i] && is_ident_char(body[i]) && ti < sizeof(token) - 1) {
                token[ti++] = body[i++];
            }
            token[ti] = '\0';

            for (int p = 0; p < param_count; p++) {
                if (strcmp(token, params[p]) == 0) {
                    size_t alen = strlen(args[p]);
                    if (oi + alen >= out_size) alen = out_size - 1 - oi;
                    memcpy(out + oi, args[p], alen);
                    oi += alen;
                    replaced = 1;
                    break;
                }
            }
            if (!replaced) {
                size_t tlen = strlen(token);
                if (oi + tlen >= out_size) tlen = out_size - 1 - oi;
                memcpy(out + oi, token, tlen);
                oi += tlen;
            }
        } else {
            out[oi++] = body[i++];
        }
    }
    out[oi] = '\0';
}

void replace_macros(char line[])
{
    char result[MAX_LINE];
    size_t ri = 0;
    size_t i = 0;

    result[0] = '\0';

    while (line[i] != '\0' && ri < sizeof(result) - 1) {
        if (line[i] == '"' || line[i] == '\'') {
            char quote = line[i];
            result[ri++] = line[i++];
            while (line[i] != '\0' && ri < sizeof(result) - 1) {
                result[ri++] = line[i];
                if (line[i] == '\\' && line[i + 1] != '\0' && ri < sizeof(result) - 1) {
                    i++;
                    result[ri++] = line[i++];
                } else if (line[i++] == quote) {
                    break;
                }
            }
        } else if (is_ident_start(line[i])) {
            char word[64];
            size_t wi = 0;
            int matched = -1;

            while (line[i] && is_ident_char(line[i]) && wi < sizeof(word) - 1) {
                word[wi++] = line[i++];
            }
            word[wi] = '\0';

            for (int m = 0; m < macro_count; m++) {
                if (strcmp(word, macros[m].name) == 0) {
                    matched = m;
                    break;
                }
            }

            if (matched >= 0 && macros[matched].param_count < 0) {
                size_t vlen = strlen(macros[matched].value);
                if (ri + vlen >= sizeof(result)) vlen = sizeof(result) - 1 - ri;
                memcpy(result + ri, macros[matched].value, vlen);
                ri += vlen;
            } else if (matched >= 0 && macros[matched].param_count >= 0) {
                size_t k = i;
                while (line[k] == ' ' || line[k] == '\t') k++;

                if (line[k] == '(') {
                    char args[8][256] = {{0}};
                    int argc_found = 0;
                    int depth = 1;
                    size_t ai = 0;
                    k++;

                    while (line[k] != '\0' && depth > 0) {
                        if (line[k] == '(') {
                            depth++;
                            if (argc_found < 8 && ai < sizeof(args[0]) - 1)
                                args[argc_found][ai++] = line[k];
                        } else if (line[k] == ')') {
                            depth--;
                            if (depth > 0 && argc_found < 8 && ai < sizeof(args[0]) - 1)
                                args[argc_found][ai++] = line[k];
                        } else if (line[k] == ',' && depth == 1) {
                            if (argc_found < 8) args[argc_found][ai] = '\0';
                            argc_found++;
                            ai = 0;
                        } else {
                            if (argc_found < 8 && ai < sizeof(args[0]) - 1) {
                                if (!(ai == 0 && (line[k] == ' ' || line[k] == '\t')))
                                    args[argc_found][ai++] = line[k];
                            }
                        }
                        k++;
                    }
                    if (argc_found < 8) args[argc_found][ai] = '\0';
                    if (args[0][0] != '\0' || argc_found > 0) argc_found++;

                    if (depth == 0 && argc_found == macros[matched].param_count) {
                        char expanded[MAX_LINE];
                        expand_body(macros[matched].value,
                                    macros[matched].param_count,
                                    macros[matched].params,
                                    args,
                                    expanded,
                                    sizeof(expanded));
                        size_t elen = strlen(expanded);
                        if (ri + elen >= sizeof(result)) elen = sizeof(result) - 1 - ri;
                        memcpy(result + ri, expanded, elen);
                        ri += elen;
                        i = k;
                    } else {
                        size_t wlen = strlen(word);
                        if (ri + wlen >= sizeof(result)) wlen = sizeof(result) - 1 - ri;
                        memcpy(result + ri, word, wlen);
                        ri += wlen;
                    }
                } else {
                    size_t wlen = strlen(word);
                    if (ri + wlen >= sizeof(result)) wlen = sizeof(result) - 1 - ri;
                    memcpy(result + ri, word, wlen);
                    ri += wlen;
                }
            } else {
                size_t wlen = strlen(word);
                if (ri + wlen >= sizeof(result)) wlen = sizeof(result) - 1 - ri;
                memcpy(result + ri, word, wlen);
                ri += wlen;
            }
        } else {
            result[ri++] = line[i++];
        }
    }

    result[ri] = '\0';
    strcpy(line, result);
}
