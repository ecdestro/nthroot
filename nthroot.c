#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static int is_even_int(double val) {
    double int_part;
    if (modf(val, &int_part) != 0.0) {
        return 0;
    }
    return fmod(fabs(int_part), 2.0) == 0.0;
}

static int is_odd_int(double val) {
    double int_part;
    if (modf(val, &int_part) != 0.0) {
        return 0;
    }
    return fmod(fabs(int_part), 2.0) == 1.0;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <radicand> <index>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *end1 = NULL;
    char *end2 = NULL;
    errno = 0;
    double radicand = strtod(argv[1], &end1);
    double index = strtod(argv[2], &end2);

    if (errno != 0 || end1 == argv[1] || *end1 != '\0' ||
        end2 == argv[2] || *end2 != '\0' || !isfinite(radicand) || !isfinite(index)) {
        fprintf(stderr, "Error: both arguments must be finite numbers.\n");
        return EXIT_FAILURE;
    }

    if (index == 0.0) {
        fprintf(stderr, "Error: root index cannot be zero.\n");
        return EXIT_FAILURE;
    }

    if (radicand < 0.0 && is_even_int(index)) {
        fprintf(stderr, "Error: even root of a negative number is not real.\n");
        return EXIT_FAILURE;
    }

    double root;
    if (radicand < 0.0 && is_odd_int(index)) {
        root = -pow(fabs(radicand), 1.0 / index);
    } else {
        root = pow(radicand, 1.0 / index);
    }

    printf("%.5f root of %.5f is %.5f\n", index, radicand, root);
    return EXIT_SUCCESS;
}