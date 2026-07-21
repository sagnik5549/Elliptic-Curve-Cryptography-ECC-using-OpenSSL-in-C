#include "ecc_sign.h"

#include <stdio.h>
#include <string.h>

#include <openssl/ecdsa.h>
#include <openssl/sha.h>
#include <openssl/err.h>

int sign_message(
    EC_KEY *key,
    const unsigned char *message,
    size_t message_len,
    unsigned char *signature,
    unsigned int *signature_len)
{
    if (key == NULL ||
        message == NULL ||
        signature == NULL ||
        signature_len == NULL)
    {
        fprintf(stderr, "Invalid arguments to sign_message().\n");
        return 0;
    }

    unsigned char hash[SHA256_DIGEST_LENGTH];

    /* Hash the message */
    SHA256(message, message_len, hash);

    /* Sign the hash */
    if (!ECDSA_sign(
            0,
            hash,
            SHA256_DIGEST_LENGTH,
            signature,
            signature_len,
            key))
    {
        ERR_print_errors_fp(stderr);
        return 0;
    }

    return 1;
}

int verify_signature(
    EC_KEY *key,
    const unsigned char *message,
    size_t message_len,
    const unsigned char *signature,
    unsigned int signature_len)
{
    if (key == NULL ||
        message == NULL ||
        signature == NULL)
    {
        fprintf(stderr, "Invalid arguments to verify_signature().\n");
        return -1;
    }

    unsigned char hash[SHA256_DIGEST_LENGTH];

    /* Hash the original message */
    SHA256(message, message_len, hash);

    /* Verify signature */
    int result = ECDSA_verify(
        0,
        hash,
        SHA256_DIGEST_LENGTH,
        signature,
        signature_len,
        key);

    if (result < 0)
    {
        ERR_print_errors_fp(stderr);
    }

    return result;
}