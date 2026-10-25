#include <stdio.h>
#include <string.h>
#include <unistd.h>

int puts(const char *s) {
    if (write(1, s, strlen(s)) < 0) {
        // case of failure
        return -1;
    }

    if (write(1, "\n", 1) < 0) {
        // case of failure
        return -1;
    }

    return 1;
}
