#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

#include <openssl/rand.h>
#include <openssl/err.h>

void print_hex(
    const char *label,
    const unsigned char *data,
    size_t len)
{
    size_t i;

    printf("%s (%zu bytes):\n", label, len);

    for (i = 0; i < len; i++)
    {
        printf("%02X", data[i]);

        if ((i + 1) % 16 == 0)
            printf("\n");
        else
            printf(" ");
    }

    if (len % 16 != 0)
        printf("\n");

    printf("\n");
}

int generate_random_bytes(
    unsigned char *buffer,
    int length)
{
    if (RAND_bytes(buffer, length) != 1)
    {
        ERR_print_errors_fp(stderr);
        return 0;
    }

    return 1;
}

void handle_openssl_error(void)
{
    ERR_print_errors_fp(stderr);
    exit(EXIT_FAILURE);
}