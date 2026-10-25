#include <time.h>
#include <internal/syscall.h>
#include <errno.h>

int nanosleep(const struct timespec *duration, struct timespec *rem) {
    int ok = syscall(__NR_nanosleep, duration, rem);

    // case of failure
    if (ok < 0) {
        errno = -ok;
        return -1;
    }

    return 0;
}
