// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>

char *strcpy(char *destination, const char *source)
{
	/* TODO: Implement strcpy(). */
	size_t len = strlen(source);

	for (size_t i = 0; i < len; i++) {
		destination[i] = source[i];
	}

	destination[len] = '\0';

	return destination;
}

char *strncpy(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncpy(). */
	for (size_t i = 0; i < len; i++) {
		destination[i] = source[i];
	}

	return destination;
}

char *strcat(char *destination, const char *source)
{
	/* TODO: Implement strcat(). */
	size_t len_source = strlen(source);
	size_t idx_dest = strlen(destination);

	for (size_t i = 0; i < len_source; i++) {
		destination[idx_dest] = source[i];
		idx_dest++;
	}

	destination[idx_dest] = '\0';

	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncat(). */
	size_t idx_dest = strlen(destination);

	for (size_t i = 0; i < len; i++) {
		destination[idx_dest] = source[i];
		idx_dest++;
	}

	destination[idx_dest] = '\0';

	return destination;
}

int strcmp(const char *str1, const char *str2)
{
	/* TODO: Implement strcmp(). */

	while (*str1 != '\0' && *str1 == *str2) {
		str1++;
		str2++;
	}

	return *str1 - *str2;
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	/* TODO: Implement strncmp(). */
	if (len == 0) {
		return 0;
	}

	size_t idx = 0;

	while (*str1 != '\0' && *str1 == *str2 && idx < len) {
		str1++;
		str2++;

		idx++;
	}

	if (idx == len) {
		return 0;
	}

	return *str1 - *str2;
}

size_t strlen(const char *str)
{
	size_t i = 0;

	for (; *str != '\0'; str++, i++)
		;

	return i;
}

char *strchr(const char *str, int c)
{
	/* TODO: Implement strchr(). */
	
	do {
		if (*str == (char)c) {
			return (char *)str;
		}

		str++;
	} while (*str != '\0');

	return NULL;
}

char *strrchr(const char *str, int c)
{
	/* TODO: Implement strrchr(). */
	int len = strlen(str);

	for (int i = len; i >= 0; i--) {
		if (str[i] == (char)c) {
			return (char *)(str + i);
		}
	}

	return NULL;
}

char *strstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strstr(). */
	if (*needle == '\0') {
		return (char *)haystack;
	}

	size_t len_n = strlen(needle);

	for (; *haystack != '\0'; haystack++) {
		size_t ok = 0; 

		for (size_t idx = 0; idx < len_n; idx++) {
			if (*(haystack + idx) == *(needle + idx)) {
				ok++;

			} else {
				break;

			}
		}

		if (ok == len_n) {
			return (char *)haystack;
		}
	}

	return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strrstr(). */
	if (*needle == '\0') {
		return (char *)haystack;
	}

	size_t len_n = strlen(needle);

	// pointer to the beggining of the substring
	char *p = NULL;

	for (; *haystack != '\0'; haystack++) {
		size_t ok = 0; 

		for (size_t idx = 0; idx < len_n; idx++) {
			if (*(haystack + idx) == *(needle + idx)) {
				ok++;

			} else {
				break;

			}
		}

		if (ok == len_n) {
			p = (char *)haystack;
		}
	}

	return p;
}

void *memcpy(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memcpy(). */
	char *dest = (char *)destination;
	const char *src = (const char *)source;

	for (size_t idx = 0; idx < num; idx++) {
		*(dest + idx) = *(src + idx);
	}

	return destination;
}

void *memmove(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memmove(). */
	char *dest = (char *)destination;
	const char *src = (const char *)source;

	if (num == 0 || dest == src) {
		return destination;
	}

	if (dest < src) {
		// destination is before source
		for (size_t idx = 0; idx < num; idx++) {
			*(dest + idx) = *(src + idx);
		}

	} else {
		// destination is after source
		for (size_t idx = num; idx > 0; idx--) {
			*(dest + idx - 1) = *(src + idx - 1);
		}
		
	}

	return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	/* TODO: Implement memcmp(). */
	const char *p1 = (const char *)ptr1;
	const char *p2 = (const char *)ptr2;

	for (size_t idx = 0; idx < num; idx++) {
		if (p1[idx] != p2[idx]) {
			return p1[idx] - p2[idx];
		}
	}

	// if num bytes are identical
	return 0;
}

void *memset(void *source, int value, size_t num)
{
	/* TODO: Implement memset(). */
	char *src = (char *)source;

	for (size_t idx = 0; idx < num; idx++) {
		*(src + idx) = (char) value;
	}

	return source;
}
