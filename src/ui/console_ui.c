#include "console_ui.h"

#include <math.h>
#include <stdbool.h>
#include <stdio.h>

static bool is_valid_vector(const vector* v) {
    if (v == NULL || v->data == NULL || v->size <= 0) {
        return false;
    }

    for (int i = 0; i < v->size; i++) {
        if (!isfinite(v->data[i])) {
            return false;
        }
    }
    return true;
}

void console_print_vector(const vector* v) {
    if (!is_valid_vector(v)) {
        printf("[ invalid vector ]\n");
        return;
    }

    printf("[ ");
    for (int i = 0; i < v->size; i++) {
        printf("%.2f ", v->data[i]);
    }
    printf("]\n");
}
