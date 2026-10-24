// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <fcntl.h>
#include <errno.h>

int stat(const char *restrict path, struct stat *restrict buf)
{
	/* TODO: Implement stat(). */
	int ok = syscall(__NR_stat, path, buf);

	// case of failure
	if (ok < 0) {
		errno = -ok;
		return -1;
	}

	return 0;
}
