#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>


char *str_duplicate(const char *s);
int read_line(const char *prompt, char *buf, size_t bufsz);
void trim(char *s);
int my_isalnum(char c);
void sanitize_filename(const char *in, char *out, size_t outsz);
void log_command(const char *msg);

#endif 
