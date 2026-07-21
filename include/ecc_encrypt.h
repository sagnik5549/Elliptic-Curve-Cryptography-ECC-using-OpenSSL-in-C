#ifndef ECC_ENCRYPT_H
#define ECC_ENCRYPT_H

#include <stddef.h>

/*
 * Encrypt plaintext using AES-256-CBC.
 *
 * key        : 32-byte AES key
 * iv         : 16-byte Initialization Vector
 * plaintext  : Input message
 * plaintext_len : Length of plaintext
 * ciphertext : Output buffer
 *
 * Returns:
 * Length of ciphertext on success
 * -1 on failure
 */
int aes_encrypt(
    const unsigned char *key,
    const unsigned char *iv,
    const unsigned char *plaintext,
    int plaintext_len,
    unsigned char *ciphertext
);

/*
 * Decrypt ciphertext using AES-256-CBC.
 *
 * key          : 32-byte AES key
 * iv           : 16-byte Initialization Vector
 * ciphertext   : Input encrypted data
 * ciphertext_len : Length of ciphertext
 * plaintext    : Output buffer
 *
 * Returns:
 * Length of plaintext on success
 * -1 on failure
 */
int aes_decrypt(
    const unsigned char *key,
    const unsigned char *iv,
    const unsigned char *ciphertext,
    int ciphertext_len,
    unsigned char *plaintext
);

#endif