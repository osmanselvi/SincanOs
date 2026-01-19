#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>

void memory_copy(char *source, char *dest, int n_bytes);
void memory_set(uint8_t *dest, uint8_t val, uint32_t len);
int strlen(char s[]);
void reverse(char s[]);
void itoa(int n, char str[]);
int strcmp(char s1[], char s2[]);
void strcpy(char *dest, char *src);
void strcat(char *dest, char *src);
void to_upper(char *s);
void append(char s[], char n);
void backspace(char s[]);

#endif
