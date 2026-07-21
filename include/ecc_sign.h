#ifndef ECC_SIGN_H
#define ECC_SIGN_H

#include <stddef.h>
#include <openssl/ec.h>

/*
 * Sign a message using ECDSA.
 *
 * key            : Private key
 * message        : Message to sign
 * message_len    : Length of message
 * signature      : Output signature buffer
 * signature_len  : Returns signature length
 *
 * Returns:
 * 1 on success
 * 0 on failure
 */
int sign_message(
    EC_KEY *key,
    const unsigned char *message,
    size_t message_len,
    unsigned char *signature,
    unsigned int *signature_len
);

/*
 * Verify an ECDSA signature.
 *
 * key            : Public key
 * message        : Original message
 * message_len    : Length of message
 * signature      : Signature buffer
 * signature_len  : Signature length
 *
 * Returns:
 * 1 = Valid
 * 0 = Invalid
 * -1 = Error
 */
int verify_signature(
    EC_KEY *key,
    const unsigned char *message,
    size_t message_len,
    const unsigned char *signature,
    unsigned int signature_len
);

#endif