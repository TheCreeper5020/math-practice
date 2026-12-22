#include "util.h"
#include "return_values.h"
#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int rand_range_rightopen(int min, int max) {
    if (min > max) return rand_range_rightopen(max, min);
    int range = max - min;
    return rand() % range + min;
}

int rand_range_inclusive(int min, int max) {
    return rand_range_rightopen(min, max+1);
}

static IOReturn read_input(char *buf, size_t size, FILE *file) {
    if (fgets(buf, size, file) == NULL) {
        if (feof(stdin)) {
            return IO_WANTS_EXIT;
        }
        else return IO_ERROR;
    }

    char *nl = strchr(buf, '\n');
    if (nl) *nl = '\0';
    else iflush(stdin);

    if (!strcmp(buf, "exit")) {
        return IO_WANTS_EXIT;
    }

    return IO_SUCCESS;
}

static IOReturn prompt_user(char *buf, size_t bufsz, const char *prompt_fmt, va_list prompt_args) {
    do {
        va_list new;
        va_copy(new, prompt_args);
        vprintf(prompt_fmt, new);
        va_end(new);
        
        IOReturn retn = read_input(buf, bufsz, stdin);
        if (retn != IO_SUCCESS) return retn;
    } while (buf[strspn(buf, " \n\r\v\t\f")] == '\0');

    return IO_SUCCESS;
}

IOReturn get_int_answer(long *result, const char *prompt_fmt, ...) {
    va_list args;
    va_start(args, prompt_fmt);

    char answer[1024];
    IOReturn retn = prompt_user(answer, sizeof(answer), prompt_fmt, args);
    va_end(args);

    if (retn != IO_SUCCESS) return retn;

    char *endp;
    *result = strtol(answer, &endp, 10);
    endp += strspn(endp, " \n\r\v\t\f");

    if (*endp) {
        return IO_INVALID_FMT;
    }

    return IO_SUCCESS;
}

IOReturn get_frac_answer(long *num, long *den, const char *prompt_fmt, ...) {
    va_list args;
    va_start(args, prompt_fmt);

    char answer[1024];
    IOReturn retn = prompt_user(answer, sizeof(answer), prompt_fmt, args);
    va_end(args);

    if (retn != IO_SUCCESS) return retn;

    if (strchr(answer, '/')) {
        int nscan;
        if (sscanf(answer, " %ld / %ld %n", num, den, &nscan) != 2) return IO_INVALID_FMT;
        if (answer[nscan] != '\0') return IO_INVALID_FMT;
        return IO_SUCCESS;
    }
    else {
        char *endp;
        *num = strtol(answer, &endp, 10);
        *den = 1;
        endp += strspn(endp, " \n\r\v\t\f");

        if (*endp) {
            return IO_INVALID_FMT;
        }

        return IO_SUCCESS;
    }
}

char read_char(char *actions, char dfl, char *prompt_fmt, ...) {
    va_list args;
    va_start(args, prompt_fmt);

    int c;
    do {
        va_list new;
        va_copy(new, args);
        vprintf(prompt_fmt, new);
        c = getchar();
        if (c != '\n' && c != EOF) iflush(stdin);
        va_end(new);
    } while (!strchr(actions, c) && c != '\n' && c != EOF);

    va_end(args);

    if (c == EOF) {
        if (feof(stdin)) return '\0';
        else return '\1';
    }
    else if (c == '\n') {
        return dfl;
    }

    return c;
}

int gcd(int x, int y) {
    int tmp;
    while (y) {
        tmp = y;
        y = x % y;
        x = tmp;
    }
    return x;
}

void iflush(FILE *ifp) {
    int c;
    while ((c = getc(ifp)) != '\n' && c != EOF);
}

void print_frac(int num, int den) {
    printf("%d", num);
    if (den != 1) {
        printf(" / %d", den);
    }
}
