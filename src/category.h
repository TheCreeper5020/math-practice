#ifndef CATEGORY_H
#define CATEGORY_H

#include "return_values.h"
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
extern const Category all_categories[CategoryCount];
extern const size_t arithmetic_count;

const char *category_name(Category category);
Category get_category(const char *str);
const Category *get_meta_category(const char *str, size_t *meta_category_count);

CategoryReturn ask_category(Category category);

#endif
