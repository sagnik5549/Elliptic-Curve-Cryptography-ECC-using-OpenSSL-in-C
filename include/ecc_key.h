#ifndef ECC_KEY_H
#define ECC_KEY_H

#include <openssl/ec.h>

/* Generate a new ECC key pair */
EC_KEY *generate_key_pair(void);

/* Save keys to PEM files */
int save_private_key(EC_KEY *key, const char *filename);
int save_public_key(EC_KEY *key, const char *filename);

/* Load keys from PEM files */
EC_KEY *load_private_key(const char *filename);
EC_KEY *load_public_key(const char *filename);

/* Free key memory */
void free_key(EC_KEY *key);

#endif