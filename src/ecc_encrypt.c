#include "ecc_encrypt.h"

#include <stdio.h>
#include <string.h>

#include <openssl/evp.h>
#include <openssl/err.h>

int aes_encrypt(
    const unsigned char *key,
    const unsigned char *iv,
    const unsigned char *plaintext,
    int plaintext_len,
    unsigned char *ciphertext)
{
    EVP_CIPHER_CTX *ctx = NULL;
    int len = 0;
    int ciphertext_len = 0;

    ctx = EVP_CIPHER_CTX_new();

    if (ctx == NULL)
    {
        ERR_print_errors_fp(stderr);
        return -1;
    }

    if (!EVP_EncryptInit_ex(
            ctx,
            EVP_aes_256_cbc(),
            NULL,
            key,
            iv))
    {
        ERR_print_errors_fp(stderr);
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    if (!EVP_EncryptUpdate(
            ctx,
            ciphertext,
            &len,
            plaintext,
            plaintext_len))
    {
        ERR_print_errors_fp(stderr);
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    ciphertext_len = len;

    if (!EVP_EncryptFinal_ex(
            ctx,
            ciphertext + len,
            &len))
    {
        ERR_print_errors_fp(stderr);
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    ciphertext_len += len;

    EVP_CIPHER_CTX_free(ctx);

    return ciphertext_len;
}

int aes_decrypt(
    const unsigned char *key,
    const unsigned char *iv,
    const unsigned char *ciphertext,
    int ciphertext_len,
    unsigned char *plaintext)
{
    EVP_CIPHER_CTX *ctx = NULL;
    int len = 0;
    int plaintext_len = 0;

    ctx = EVP_CIPHER_CTX_new();

    if (ctx == NULL)
    {
        ERR_print_errors_fp(stderr);
        return -1;
    }

    if (!EVP_DecryptInit_ex(
            ctx,
            EVP_aes_256_cbc(),
            NULL,
            key,
            iv))
    {
        ERR_print_errors_fp(stderr);
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    if (!EVP_DecryptUpdate(
            ctx,
            plaintext,
            &len,
            ciphertext,
            ciphertext_len))
    {
        ERR_print_errors_fp(stderr);
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    plaintext_len = len;

    if (!EVP_DecryptFinal_ex(
            ctx,
            plaintext + len,
            &len))
    {
        ERR_print_errors_fp(stderr);
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    plaintext_len += len;

    plaintext[plaintext_len] = '\0';

    EVP_CIPHER_CTX_free(ctx);

    return plaintext_len;
}