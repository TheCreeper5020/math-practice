#include "arithmetic.h"
#include "return_values.h"
#include "util.h"

CategoryReturn addition(void) {
    int a = rand_range_rightopen(1, 10000);
    int b = rand_range_rightopen(1, 10000);

    int res = a + b;
    long ans;
    IOReturn retn;
    do {
        retn = get_int_answer(&ans, "%d + %d = ", a, b);
        if (retn == IO_INVALID_FMT) {
            printf("Answer is not in the requested format.\n");
        }
    } while (retn == IO_INVALID_FMT);

    if (retn != IO_SUCCESS) {
        return (CategoryReturn)(retn);
    }

    if (ans == res) {
        printf("Correct!\n");
        return CATEGORY_SUCCESS;
    }
    else {
        printf("Incorrect! Correct answer was %d!\n", res);
        return CATEGORY_INVALID_ANSWER;
    }
}

CategoryReturn subtraction(void) {
    int a = rand_range_rightopen(1, 10000);
    int b = rand_range_rightopen(1, 10000);

    int res = a - b;
    long ans;
    IOReturn retn;
    do {
        retn = get_int_answer(&ans, "%d - %d = ", a, b);
        if (retn == IO_INVALID_FMT) {
            printf("Answer is not in the requested format.\n");
        }
    } while (retn == IO_INVALID_FMT);

    if (retn != IO_SUCCESS) {
        return (CategoryReturn)(retn);
    }

    if (ans == res) {
        printf("Correct!\n");
        return CATEGORY_SUCCESS;
    }
    else {
        printf("Incorrect! Correct answer was %d!\n", res);
        return CATEGORY_INVALID_ANSWER;
    }
}

CategoryReturn multiplication(void) {
    int a = rand_range_rightopen(1, 100);
    int b = rand_range_rightopen(1, 100);

    int res = a * b;
    long ans;
    IOReturn retn;
    do {
        retn = get_int_answer(&ans, "%d * %d = ", a, b);
        if (retn == IO_INVALID_FMT) {
            printf("Answer is not in the requested format.\n");
        }
    } while (retn == IO_INVALID_FMT);

    if (retn != IO_SUCCESS) {
        return (CategoryReturn)(retn);
    }

    if (ans == res) {
        printf("Correct!\n");
        return CATEGORY_SUCCESS;
    }
    else {
        printf("Incorrect! Correct answer was %d!\n", res);
        return CATEGORY_INVALID_ANSWER;
    }
}

CategoryReturn division(void) {
    int a = rand_range_rightopen(1, 100);
    int b = rand_range_rightopen(1, 100);
    int cd = gcd(a, b);
    int cm = rand_range_inclusive(1, 5);

    int ra = a / cd, rb = b / cd;
    a *= cm;
    b *= cm;

    printf("Please provide your answer as a fully reduced improper fraction or a whole number.\n");

    long ia, ib;
    IOReturn retn;
    do {
        retn = get_frac_answer(&ia, &ib, "%d / %d = ", a, b);
        if (retn == IO_INVALID_FMT) {
            printf("Answer is not in the requested format.\n");
        }
    } while (retn == IO_INVALID_FMT);

    if (retn != IO_SUCCESS) {
        return (CategoryReturn)(retn);
    }

    if (ia == ra && ib == rb) {
        printf("Correct!\n");
        return CATEGORY_SUCCESS;
    }
    else {
        printf("Incorrect! Correct answer was ");
        print_frac(ra, rb);
        printf("!\n");
        return CATEGORY_INVALID_ANSWER;
    }
}

CategoryReturn exponentiation(void) {
    int a = rand_range_inclusive(1, 20);
    int b = rand_range_inclusive(1, 5);

    int res = 1;
    for (int i = 0; i < b; i++) res *= a;

    long ans;
    IOReturn retn;
    do {
        retn = get_int_answer(&ans, "%d ^ %d = ", a, b);
        if (retn == IO_INVALID_FMT) {
            printf("Answer is not in the requested format.\n");
        }
    } while (retn == IO_INVALID_FMT);

    if (retn != IO_SUCCESS) {
        return (CategoryReturn)(retn);
    }

    if (ans == res) {
        printf("Correct!\n");
        return CATEGORY_SUCCESS;
    }
    else {
        printf("Incorrect! Correct answer was %d!\n", res);
        return CATEGORY_INVALID_ANSWER;
    }
}
