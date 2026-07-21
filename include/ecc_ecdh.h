#ifndef ECC_ECDH_H
#define ECC_ECDH_H

#include <openssl/ec.h>

/*
 * Generate a shared secret using ECDH.
 *
 * private_key : Your private key
 * peer_key    : Other person's public key
 * secret      : Output buffer
 * secret_len  : Returns length of shared secret
 *
 * Returns:
 * 1 on success
 * 0 on failure
 */
int generate_shared_secret(
    EC_KEY *private_key,
    EC_KEY *peer_key,
    unsigned char *secret,
    size_t *secret_len
);

#endif