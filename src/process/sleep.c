#include <time.h>
#include <unistd.h>

unsigned int sleep(unsigned int seconds) {
    struct timespec var;

    // whole seconds to sleep
    var.tv_sec = seconds;

    // no extra nanoseconds
    var.tv_nsec = 0;

    nanosleep(&var, NULL);

    return 0;
}
