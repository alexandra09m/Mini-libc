// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

int open(const char *filename, int flags, ...)
{
	/* TODO: Implement open system call. */

	// used only when creating a file
	mode_t mode = 0;

	if (flags & O_CREAT) {
		va_list p;
		va_start(p, flags);

		// takes file permissions
		mode = va_arg(p, mode_t);

		va_end(p);
	}

	int ok = syscall(__NR_open, filename, flags, mode);

	// case of failure 
	if (ok < 0) {
		errno = -ok;
		return -1;
	}

	return ok;
}
