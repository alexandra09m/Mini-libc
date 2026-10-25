// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

void *malloc(size_t size)
{
	/* TODO: Implement malloc(). */
	if (size == 0) {
		return NULL;
	}

	void *p;
	p = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

	if (p == MAP_FAILED) {
		return NULL;
	}

	if (mem_list_add(p, size)) {
		// in case of failure, free space reserved
		munmap(p, size);

		errno = ENOMEM;
		return NULL;
	}
	
	return p;
}

void *calloc(size_t nmemb, size_t size)
{
	/* TODO: Implement calloc(). */

	if (size == 0) {
		return NULL;
	}

	// case: nmemb * size > SIZE_MAX
	if (nmemb > __SIZE_MAX__ / size) {
		errno = ENOMEM;
		return NULL;
	}

	size_t total = nmemb * size;
	void *p = malloc(total);
	if (!p) {
		return NULL;
	}

	// for arithemetic on pointers
	char *tmp = p;

	// mmap returns memory full of 0, but in case we reutilise the block
	for (size_t i = 0; i < total; i++) {
		tmp[i] = 0;
	}

	return p;
}

void free(void *ptr)
{
	/* TODO: Implement free(). */
	if (ptr == NULL) {
		return;
	}

	struct mem_list *item = mem_list_find(ptr);
	if (!item) {
		return;
	}

	// frees the space allocated
	if (munmap(item->start, item->len)) {
		return;
	}

	// deletes and frees block metadata
	if (mem_list_del(ptr)) {
		return;
	}
}

void *realloc(void *ptr, size_t size)
{
	/* TODO: Implement realloc(). */
	if (!ptr) {
		ptr = malloc(size);
		return ptr;
	}

	if (size == 0) {
		free(ptr);
		return NULL;
	}

	struct mem_list *item = mem_list_find(ptr);
	if (!item) {
		errno = EINVAL;
		return NULL;
	}

	void *final_ptr = mremap(ptr, item->len, size, MREMAP_MAYMOVE);
	if (final_ptr == MAP_FAILED) {
		return NULL;
	}

	item->start = final_ptr;
	item->len = size;

	return final_ptr;
}

void *reallocarray(void *ptr, size_t nmemb, size_t size)
{
	/* TODO: Implement reallocarray(). */
	// in case of nmemb * size > __SIZE_MAX
	if (size == 0) {
		free(ptr);
		return NULL;
	}

	if (nmemb > __SIZE_MAX__ / size) {
		errno = ENOMEM;
		return NULL;
	}

	size_t total = nmemb * size;
	ptr = realloc(ptr, total);

	return ptr;
}
