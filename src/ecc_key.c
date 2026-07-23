#include "ecc_key.h"

#include <stdio.h>
#include <openssl/pem.h>
#include <openssl/err.h>

EC_KEY *generate_key_pair(void)
{
    EC_KEY *key = NULL;

    // Create key object using NIST P-256 curve

    key = EC_KEY_new_by_curve_name(NID_X9_62_prime256v1);

    if (key == NULL)
    {
        ERR_print_errors_fp(stderr);
        return NULL;
    }

    // Generate public/private key pair
    
    if (!EC_KEY_generate_key(key))
    {
        ERR_print_errors_fp(stderr);
        EC_KEY_free(key);
        return NULL;
    }

    return key;
}

int save_private_key(EC_KEY *key, const char *filename)
{
    FILE *fp = fopen(filename, "wb");

    if (fp == NULL)
    {
        perror("Private key file");
        return 0;
    }

    if (!PEM_write_ECPrivateKey(fp,
                                key,
                                NULL,
                                NULL,
                                0,
                                NULL,
                                NULL))
    {
        ERR_print_errors_fp(stderr);
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
}

int save_public_key(EC_KEY *key, const char *filename)
{
    FILE *fp = fopen(filename, "wb");

    if (fp == NULL)
    {
        perror("Public key file");
        return 0;
    }

    if (!PEM_write_EC_PUBKEY(fp, key))
    {
        ERR_print_errors_fp(stderr);
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
}

EC_KEY *load_private_key(const char *filename)
{
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL)
    {
        perror("Private key");
        return NULL;
    }

    EC_KEY *key = PEM_read_ECPrivateKey(fp,
                                        NULL,
                                        NULL,
                                        NULL);

    fclose(fp);

    if (key == NULL)
        ERR_print_errors_fp(stderr);

    return key;
}

EC_KEY *load_public_key(const char *filename)
{
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL)
    {
        perror("Public key");
        return NULL;
    }

    EC_KEY *key = PEM_read_EC_PUBKEY(fp,
                                     NULL,
                                     NULL,
                                     NULL);

    fclose(fp);

    if (key == NULL)
        ERR_print_errors_fp(stderr);

    return key;
}

void free_key(EC_KEY *key)
{
    if (key != NULL)
        EC_KEY_free(key);
}