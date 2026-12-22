#include "category.h"
#include "return_values.h"
#include "util.h"
#include <ctype.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

void update_selection(bool selection[static CategoryCount], size_t *num_selected, Category category, bool remove) {
    if (selection[category] != !remove) {
        if (remove) (*num_selected)--;
        else (*num_selected)++;
    }
    selection[category] = !remove;
}

bool process_selection(bool selection[static CategoryCount], size_t *num_selected, char *new_category, bool remove) {
    Category category = get_category(new_category);
    if (category != CategoryCount) {
        update_selection(selection, num_selected, category, remove);
        return true;
    }

    // attempt to get meta-category
    size_t meta_category_count;
    const Category *meta_category = get_meta_category(new_category, &meta_category_count);
    if (!meta_category) {
        return false;
    }
    for (size_t i = 0; i < meta_category_count; i++) {
        update_selection(selection, num_selected, meta_category[i], remove);
    }

    return true;
}

IOReturn read_user_categories(bool selection[static CategoryCount], size_t *num_selected) {
    if (!num_selected) return IO_INVALID_FMT;

    char input[1024];
    while (1) {
        printf("Enter category selection, or type 'end' to lock in category choices: ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            if (feof(stdin)) return IO_WANTS_EXIT;
            else return IO_ERROR;
        }

        bool remove_next = false;
        for (char *tok = strtok(input, " \n\r\t\v\f"); tok; tok = strtok(NULL, " \n\r\t\v\f")) {
            if (!strcmp(tok, "end")) {
                return IO_SUCCESS;
            }
            else if (!strcmp(tok, "not")) {
                remove_next = true;
            }
            else {
                if (!process_selection(selection, num_selected, tok, remove_next)) {
                    fprintf(stderr, "Invalid category: '%s'\n", tok);
                }
                remove_next = false;
            }
        }
    }
}

static inline double elapsed_seconds(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1e9;
}


int main(int argc, char **argv) {
    bool selected[CategoryCount] = { false };
    size_t num_selected = 0;

    if (argc > 1) {
        for (int i = 1; i < argc; i++) {
            if (!process_selection(selected, &num_selected, argv[i], false)) {
                fprintf(stderr, "Invalid category: '%s'\n", argv[i]);
            }
        }
        if (num_selected == 0) {
            printf("Please select at least one category.\n");
        }
    }
    while (1) {
        if (num_selected != 0) {
            printf("Selected %zu %s:\n", num_selected, num_selected > 1 ? "categories" : "category");
            for (Category i = 0; i < CategoryCount; i++) {
                if (selected[i]) {
                    printf("* %s\n", category_name(i));
                }
            }

            char c = read_char("yYnN", 'y', "Are you satisfied with your %s? (Y/n): ", num_selected > 1 ? "choices" : "choice");
            switch (c) {
                case '\0': case '\1':
                    return c;
                case 'y': case 'Y':
                    goto done_reading_categories;
                default:
                    break;
            }
        }

        IOReturn retn = read_user_categories(selected, &num_selected);
        switch (retn) {
            case IO_SUCCESS: break;
            case IO_WANTS_EXIT:
                return 0;
            case IO_ERROR:
                printf("IO error!\n");
                return 1;
            default:
                printf("Internal program error\n");
                return 1;
        }
        if (num_selected == 0) {
            printf("Please select at least one category.\n");
        }
    }

done_reading_categories: {}
    Category selection[CategoryCount];
    num_selected = 0;

    for (Category i = 0; i < CategoryCount; i++) {
        if (selected[i]) {
            selection[num_selected++] = i;
        }
    }

    unsigned long answered = 0;
    unsigned long correct = 0;
    double total_time = 0.0;
    double total_time_on_correct = 0.0;

    srand(time(NULL));
    while (1) {
        Category ask = selection[rand() % num_selected];
        struct timespec start, end;

        clock_gettime(CLOCK_MONOTONIC, &start);
        CategoryReturn ret = ask_category(ask);
        clock_gettime(CLOCK_MONOTONIC, &end);

        switch (ret) {
            case CATEGORY_SUCCESS:
                correct++;
                total_time_on_correct += elapsed_seconds(start, end);
                [[fallthrough]];
            case CATEGORY_INVALID_ANSWER:
            case CATEGORY_INVALID_FORMAT:
                answered++;
                total_time += elapsed_seconds(start, end);
                break;
            case CATEGORY_IO_FAILURE:
                fprintf(stderr, "IO error!\n");
                return 1;
            case CATEGORY_WANTS_EXIT:
                goto exit;
            default:
                fprintf(stderr, "Unknown error!\n");
                return 1;
        }
    }

exit:
    if (answered > 0) {
        printf("\nSummary:\n");
        printf("* Questions correct: %lu/%lu (%lG%% accuracy)\n", correct, answered, (double)(correct)/(double)(answered) * 100);
        printf("* Average time to answer question: %lGs\n", total_time / answered);
        if (correct > 0)
            printf("* Average time to answer correctly: %lGs\n", total_time_on_correct / correct);
        if (answered - correct > 0)
            printf("* Average time to answer incorrectly: %lGs\n", (total_time - total_time_on_correct) / (answered - correct));
    }

    return 0;
}
