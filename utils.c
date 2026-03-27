#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

char *str_duplicate(const char *s)
{
    if (s == NULL)
        return NULL;
    int len = 0;
    while (s[len] != '\0')
        len++;
    char *p = (char *)malloc(len + 1);
    if (!p)
    {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }
    for (int i = 0; i < len; ++i)
        p[i] = s[i];
    p[len] = '\0';
    return p;
}

int read_line(const char *prompt, char *buf, size_t bufsz)
{
    if (prompt)
        fputs(prompt, stdout);
    if (!fgets(buf, (int)bufsz, stdin))
        return 0;
    size_t i = 0;
    while (buf[i] != '\0')
    {
        if (buf[i] == '\n')
        {
            buf[i] = '\0';
            break;
        }
        i++;
    }
    return 1;
}

/* trim leading and trailing whitespace (uses isspace) */
void trim(char *s)
{
    if (!s)
        return;

    /* Trim leading spaces */
    int start = 0;
    while (s[start] != '\0' && isspace((unsigned char)s[start]))
    {
        start++;
    }

    if (start > 0)
    {
        int i = 0;
        while (s[start + i] != '\0')
        {
            s[i] = s[start + i];
            i++;
        }
        s[i] = '\0';
    }

    /* Trim trailing spaces */
    int len = 0;
    while (s[len] != '\0')
    {
        len++;
    }

    while (len > 0 && isspace((unsigned char)s[len - 1]))
    {
        s[len - 1] = '\0';
        len--;
    }
}

void sanitize_filename(const char *in, char *out, size_t outsz)
{
    size_t i = 0, j = 0;
    while (in[i] != '\0' && j + 1 < outsz)
    {
        char c = in[i];
        if (isalnum(c) || c == '-' || c == '_' || c == '.')
            out[j++] = c;
        else
            out[j++] = '_';
        i++;
    }
    out[j] = '\0';
}

/* append message to history.log */
void log_command(const char *msg)
{
    FILE *f = fopen("history.log", "a");
    if (!f)
        return;
    fprintf(f, "%s\n", msg);
    fclose(f);
}
