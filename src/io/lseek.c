// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>

off_t lseek(int fd, off_t offset, int whence)
{
	/* TODO: Implement lseek(). */
	int ok = syscall(__NR_lseek, fd, offset, whence);

	// case of failure 
	if (ok < 0) {
		errno = -ok;
		return -1;
	}

	return ok;
}
