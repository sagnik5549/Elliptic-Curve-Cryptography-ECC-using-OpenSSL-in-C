#include "ecc_ecdh.h"

#include <stdio.h>
#include <openssl/ecdh.h>
#include <openssl/err.h>

int generate_shared_secret(
    EC_KEY *private_key,
    EC_KEY *peer_key,
    unsigned char *secret,
    size_t *secret_len)
{
    if (private_key == NULL ||
        peer_key == NULL ||
        secret == NULL ||
        secret_len == NULL)
    {
        fprintf(stderr, "Invalid input to generate_shared_secret().\n");
        return 0;
    }

    /* Get the ECC group */
    const EC_GROUP *group = EC_KEY_get0_group(private_key);

    if (group == NULL)
    {
        fprintf(stderr, "Failed to get EC group.\n");
        return 0;
    }

    /* Maximum possible shared secret size */
    int field_size = (EC_GROUP_get_degree(group) + 7) / 8;

    int len = ECDH_compute_key(
        secret,
        field_size,
        EC_KEY_get0_public_key(peer_key),
        private_key,
        NULL);

    if (len <= 0)
    {
        ERR_print_errors_fp(stderr);
        return 0;
    }

    *secret_len = (size_t)len;

    return 1;
}