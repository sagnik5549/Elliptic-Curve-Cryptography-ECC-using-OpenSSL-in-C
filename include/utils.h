#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

/*
 * Print binary data in hexadecimal format.
 */
void print_hex(
    const char *label,
    const unsigned char *data,
    size_t len
);

/*
 * Generate cryptographically secure random bytes.
 *
 * Returns:
 * 1 on success
 * 0 on failure
 */
int generate_random_bytes(
    unsigned char *buffer,
    int length
);

/*
 * Print OpenSSL errors and terminate the program.
 */
void handle_openssl_error(void);

#endif