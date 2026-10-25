// SPDX-License-Identifier: BSD-3-Clause

#include <sys/mman.h>
#include <errno.h>
#include <internal/syscall.h>

void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset)
{
	/* TODO: Implement mmap(). */
	long ok = syscall(__NR_mmap, addr, length, prot, flags, fd, offset);

	// case of failure
	if (ok < 0) {
		errno = -ok;
		return MAP_FAILED;
	}

	return (void *)ok;
}

void *mremap(void *old_address, size_t old_size, size_t new_size, int flags)
{
	/* TODO: Implement mremap(). */
	long ok = syscall(__NR_mremap, old_address, old_size, new_size, flags);

	if (ok < 0) {
		errno = -ok;
		return MAP_FAILED;
	}

	return (void *)ok;
}

int munmap(void *addr, size_t length)
{
	/* TODO: Implement munmap(). */
	long ok = syscall(__NR_munmap, addr, length);

	// case of failure
	if (ok < 0) {
		errno = -ok;
		return -1;
	}

	return 0;
}
