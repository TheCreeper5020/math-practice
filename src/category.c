#include "category.h"
#include "arithmetic.h"
#include <limits.h>
#include <string.h>
#include <stdbool.h>

const Category arithmetic[] = {
    Addition,
    Subtraction,
    Multiplication,
    Division,
    Exponentiation,
};

const Category all_categories[CategoryCount] = {
    Addition,
    Subtraction,
    Multiplication,
    Division,
    Exponentiation,
};

const size_t arithmetic_count = sizeof(arithmetic)/sizeof(arithmetic[0]);

CategoryReturn ask_category(Category category) {
    switch (category) {
        case Addition:          return addition();
        case Subtraction:       return subtraction();
        case Multiplication:    return multiplication();
        case Division:          return division();
        case Exponentiation:    return exponentiation();
        default:                return false;
    }
}

const Category *get_meta_category(const char *str, size_t *meta_category_count) {
    if (!strcmp(str, "all")) {
        *meta_category_count = CategoryCount;
        return all_categories;
    }
    else if (!strcmp(str, "arithmetic")) {
        *meta_category_count = arithmetic_count;
        return arithmetic;
    }
    else return NULL;
}

const char *category_name(Category category) {
    switch (category) {
        case Addition:          return "addition";
        case Subtraction:       return "subtraction";
        case Multiplication:    return "multiplication";
        case Division:          return "division";
        case Exponentiation:    return "exponentiation";
        default:                return "unknown";
    }
}

Category get_category(const char *str) {
    for (size_t i = 0; i < CategoryCount; i++) {
        const char *name = category_name(all_categories[i]);
        if (!strcmp(str, name)) return all_categories[i];
    }
    return CategoryCount;
}
