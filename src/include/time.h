#ifndef __TIME_H_
#define __TIME_H_

typedef long time_t;

struct timespec {
    time_t tv_sec;
    long tv_nsec;
};

int nanosleep(const struct timespec *duration, struct timespec *rem);

#endif
