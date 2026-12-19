#include "category.h"
#include "arithmetic.h"
#include <limits.h>
#include <string.h>

const Category arithmetic[] = {
    Addition,
    Subtraction,
    Multiplication,
    Division,
    Exponentiation,
};

const size_t arithmetic_count = sizeof(arithmetic)/sizeof(arithmetic[0]);

int ask_category(Category category) {
    switch (category) {
        case Addition:          return addition();
        case Subtraction:       return subtraction();
        case Multiplication:    return multiplication();
        case Division:          return division();
        case Exponentiation:    return exponentiation();
        default:                return INT_MIN;
    }
}

const Category *get_meta_category(const char *str) {
    if (!strcmp(str, "arithmetic")) return arithmetic;
    else                            return NULL;
}

Category get_category(const char *str) {
    if      (!strcmp(str, "addition"))          return Addition;
    else if (!strcmp(str, "subtraction"))       return Subtraction;
    else if (!strcmp(str, "multiplication"))    return Multiplication;
    else if (!strcmp(str, "division"))          return Division;
    else if (!strcmp(str, "exponentiation"))    return Exponentiation;
    else                                        return CategoryCount;
}
