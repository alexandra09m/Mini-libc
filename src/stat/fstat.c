// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <errno.h>

int fstat(int fd, struct stat *st)
{
	/* TODO: Implement fstat(). */
	int ok = syscall(__NR_fstat, fd, st);

	// case of failure
	if (ok < 0) {
		errno = -ok;
		return -1;
	}

	return 0;
}
