#ifndef UTIL_H
#define UTIL_H

#include "return_values.h"
#include <stdio.h>

// Generates an integer between [min, max)
int rand_range_rightopen(int min, int max);

// Generates an integer between [min, max]
int rand_range_inclusive(int min, int max);

IOReturn get_int_answer(long *result, const char *prompt_fmt, ...);
IOReturn get_frac_answer(long *num, long *den, const char *prompt_fmt, ...);

void print_frac(int num, int den);

char read_char(char *actions, char dfl, char *prompt_fmt, ...);

int gcd(int a, int b);

void iflush(FILE *ifp);

#endif
