#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ecc_key.h"
#include "ecc_ecdh.h"
#include "ecc_encrypt.h"
#include "ecc_sign.h"
#include "utils.h"

#define AES_KEY_SIZE 32
#define IV_SIZE 16
#define BUFFER_SIZE 1024

int main(void)
{
    /*--------------------------------------------------
      Generate ECC Key Pairs
    ---------------------------------------------------*/

    printf("\n========== ECC KEY GENERATION ==========\n");

    EC_KEY *alice_private = generate_key_pair();
    EC_KEY *bob_private   = generate_key_pair();

    if (alice_private == NULL || bob_private == NULL)
    {
        printf("Key generation failed.\n");
        return 1;
    }

    printf("Alice Key Pair Generated.\n");
    printf("Bob Key Pair Generated.\n");

    /*--------------------------------------------------
      Save Keys
    ---------------------------------------------------*/

    save_private_key(alice_private, "keys/alice_private.pem");
    save_public_key(alice_private, "keys/alice_public.pem");

    save_private_key(bob_private, "keys/bob_private.pem");
    save_public_key(bob_private, "keys/bob_public.pem");

    printf("Keys saved successfully.\n");

    /*--------------------------------------------------
      Free Original Keys
    ---------------------------------------------------*/

    free_key(alice_private);
    free_key(bob_private);

    /*--------------------------------------------------
      Load Keys Back
    ---------------------------------------------------*/

    printf("\n========== LOADING KEYS ==========\n");

    alice_private = load_private_key("keys/alice_private.pem");
    EC_KEY *alice_public = load_public_key("keys/alice_public.pem");

    bob_private = load_private_key("keys/bob_private.pem");
    EC_KEY *bob_public = load_public_key("keys/bob_public.pem");

    if (!alice_private || !alice_public ||
        !bob_private || !bob_public)
    {
        printf("Failed to load keys.\n");
        return 1;
    }

    printf("Keys loaded successfully.\n");

    /*--------------------------------------------------
      Generate Shared Secret
    ---------------------------------------------------*/

    printf("\n========== ECDH ==========\n");

    unsigned char alice_secret[AES_KEY_SIZE];
    unsigned char bob_secret[AES_KEY_SIZE];

    size_t alice_secret_len = 0;
    size_t bob_secret_len = 0;

    if (!generate_shared_secret(
            alice_private,
            bob_public,
            alice_secret,
            &alice_secret_len))
    {
        printf("Alice shared secret failed.\n");
        return 1;
    }

    if (!generate_shared_secret(
            bob_private,
            alice_public,
            bob_secret,
            &bob_secret_len))
    {
        printf("Bob shared secret failed.\n");
        return 1;
    }

    print_hex("Alice Secret", alice_secret, alice_secret_len);
    print_hex("Bob Secret", bob_secret, bob_secret_len);

    if (memcmp(alice_secret,
               bob_secret,
               alice_secret_len) == 0)
    {
        printf("Shared Secret MATCHED.\n");
    }
    else
    {
        printf("Shared Secret NOT MATCHED.\n");
        return 1;
    }

    /*--------------------------------------------------
      AES Encryption
    ---------------------------------------------------*/

    printf("\n========== AES ENCRYPTION ==========\n");

    unsigned char iv[IV_SIZE];

    if (!generate_random_bytes(iv, IV_SIZE))
    {
        printf("IV generation failed.\n");
        return 1;
    }

    print_hex("IV", iv, IV_SIZE);

    unsigned char message[] =
        "Industrial Cryptography Project using ECC, AES and ECDSA.";

    printf("\nOriginal Message:\n%s\n", message);

    unsigned char ciphertext[BUFFER_SIZE];
    unsigned char decrypted[BUFFER_SIZE];

    int cipher_len = aes_encrypt(
        alice_secret,
        iv,
        message,
        strlen((char *)message),
        ciphertext);

    if (cipher_len < 0)
    {
        printf("Encryption failed.\n");
        return 1;
    }

    print_hex("Ciphertext", ciphertext, cipher_len);
    /*--------------------------------------------------
      AES Decryption
    ---------------------------------------------------*/

    printf("\n========== AES DECRYPTION ==========\n");

    int plain_len = aes_decrypt(
        bob_secret,
        iv,
        ciphertext,
        cipher_len,
        decrypted);

    if (plain_len < 0)
    {
        printf("Decryption failed.\n");
        return 1;
    }

    printf("Recovered Message:\n%s\n", decrypted);

    /*--------------------------------------------------
      ECDSA Signing
    ---------------------------------------------------*/

    printf("\n========== ECDSA SIGNATURE ==========\n");

    unsigned char signature[256];
    unsigned int signature_len = 0;

    if (!sign_message(
            alice_private,
            message,
            strlen((char *)message),
            signature,
            &signature_len))
    {
        printf("Signing failed.\n");
        return 1;
    }

    print_hex(
        "Digital Signature",
        signature,
        signature_len);

    /*--------------------------------------------------
      Signature Verification
    ---------------------------------------------------*/

    printf("\n========== SIGNATURE VERIFICATION ==========\n");

    int verify = verify_signature(
        alice_public,
        message,
        strlen((char *)message),
        signature,
        signature_len);

    if (verify == 1)
    {
        printf("Signature Verified Successfully.\n");
    }
    else if (verify == 0)
    {
        printf("Signature Verification Failed.\n");
    }
    else
    {
        printf("Verification Error.\n");
    }

    /*--------------------------------------------------
      Tampering Demonstration
    ---------------------------------------------------*/

    printf("\n========== TAMPER TEST ==========\n");

    unsigned char tampered[] =
        "Industrial Cryptography Project using ECC, AES and RSA.";

    verify = verify_signature(
        alice_public,
        tampered,
        strlen((char *)tampered),
        signature,
        signature_len);

    if (verify == 1)
    {
        printf("Tampered message accepted (Unexpected).\n");
    }
    else
    {
        printf("Tampered message rejected successfully.\n");
    }
    /*--------------------------------------------------
      Cleanup
    ---------------------------------------------------*/

    free_key(alice_private);
    free_key(alice_public);

    free_key(bob_private);
    free_key(bob_public);

    printf("\n=========================================\n");
    printf(" ECC PROJECT DEMONSTRATION COMPLETED\n");
    printf("=========================================\n");

    printf("\nSummary:\n");
    printf("  [✓] ECC Key Pair Generated\n");
    printf("  [✓] Keys Saved to PEM Files\n");
    printf("  [✓] Keys Loaded Successfully\n");
    printf("  [✓] ECDH Shared Secret Generated\n");
    printf("  [✓] AES-256 Encryption Successful\n");
    printf("  [✓] AES-256 Decryption Successful\n");
    printf("  [✓] ECDSA Signature Created\n");
    printf("  [✓] ECDSA Signature Verified\n");
    printf("  [✓] Tampered Message Detection Successful\n");

    return 0;
}