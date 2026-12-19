#ifndef CATEGORY_H
#define CATEGORY_H

#include <stddef.h>

typedef enum Category {
    // Arithmetic
    Addition,
    Subtraction,
    Multiplication,
    Division,
    Exponentiation,

    CategoryCount,
} Category;

extern const Category arithmetic[];
extern const size_t arithmetic_count;

Category get_category(const char *str);
const Category *get_meta_category(const char *str);

int ask_category(Category category);

#endif
