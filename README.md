# Elliptic Curve Cryptography (ECC) using OpenSSL in C

A complete implementation of **Elliptic Curve Cryptography (ECC)** using the **OpenSSL** library in **C**. This project demonstrates secure communication through **Elliptic Curve Diffie-Hellman (ECDH)** key exchange, **AES-256** symmetric encryption, and **Elliptic Curve Digital Signature Algorithm (ECDSA)** for authentication and integrity.

---

## 📖 Overview

Modern cryptographic systems use a combination of asymmetric and symmetric cryptography to provide secure communication. This project demonstrates a complete cryptographic workflow where two users (Alice and Bob):

1. Generate their ECC key pairs.
2. Exchange public keys.
3. Derive an identical shared secret using ECDH.
4. Use the shared secret to perform AES-256 encryption and decryption.
5. Digitally sign messages using ECDSA.
6. Verify signatures to ensure authenticity.
7. Detect tampered messages through signature verification.

The implementation is entirely written in C using the OpenSSL cryptographic library.

---
# Scenario

Consider two users, **Alice** and **Bob**, who wish to communicate securely over an insecure network such as the Internet. They want to ensure that:

- No unauthorized user can read their messages.
- The receiver can verify that the message was sent by the genuine sender.
- Any modification of the message during transmission can be detected.

To achieve this, the project follows the workflow below:

### Step 1 – ECC Key Generation

Both Alice and Bob independently generate their own **Elliptic Curve Cryptography (ECC)** key pairs consisting of:

- Private Key (kept secret)
- Public Key (shared with others)

```
Alice
Private Key  ─────────────┐
                           ├──► Public Key
Public Key   ◄─────────────┘

Bob
Private Key  ─────────────┐
                           ├──► Public Key
Public Key   ◄─────────────┘
```

---

### Step 2 – Public Key Exchange

Alice and Bob exchange **only their public keys**.

```
Alice ---------------- Public Key ----------------► Bob

Bob ------------------ Public Key ----------------► Alice
```

The private keys never leave their respective owners.

---

### Step 3 – Shared Secret Generation (ECDH)

Using:

- their own private key
- the other user's public key

both users independently compute the **same shared secret** using the Elliptic Curve Diffie-Hellman (ECDH) algorithm.

```
Alice:
PrivateA + PublicB
        │
        ▼
Shared Secret

Bob:
PrivateB + PublicA
        │
        ▼
Shared Secret
```

Although both perform different computations, they obtain an **identical shared secret**, which is never transmitted across the network.

---

### Step 4 – AES Encryption

The shared secret is used as the **AES-256 symmetric encryption key**.

Alice encrypts her plaintext message:

```
Plaintext
      │
      ▼
AES-256 Encryption
      │
      ▼
Ciphertext
```

Only someone possessing the same shared secret (Bob) can decrypt the ciphertext.

---

### Step 5 – AES Decryption

Bob receives the encrypted message.

Using the shared secret generated through ECDH, Bob decrypts the ciphertext and successfully recovers the original plaintext.

```
Ciphertext
      │
      ▼
AES-256 Decryption
      │
      ▼
Original Message
```

---

### Step 6 – Digital Signature (ECDSA)

Before sending the encrypted message, Alice digitally signs it using **ECDSA** and her private key.

```
Message
    │
    ▼
SHA-256 Hash
    │
    ▼
ECDSA Signature
```

The signature proves that the message genuinely originated from Alice.

---

### Step 7 – Signature Verification

Bob verifies the received signature using Alice's public key.

If the verification succeeds:

- The sender is authenticated.
- The message has not been altered.

```
Message
      │
      ▼
ECDSA Verification
      │
      ▼
✓ Signature Valid
```

---

### Step 8 – Tampering Detection

If an attacker modifies even a single character of the message during transmission,

```
Original Message
        │
        ▼
Tampered Message
        │
        ▼
Signature Verification
        │
        ▼
✗ Verification Failed
```

the digital signature verification fails immediately, indicating that the message integrity has been compromised.

---

## Overall Communication Flow

```
                Alice                                   Bob
                  │                                       │
                  │ Generate ECC Keys                     │
                  │──────────────────────────────────────▶│
                  │◀──────────────────────────────────────│
                  │ Exchange Public Keys                  │
                  │                                       │
                  │ Generate Shared Secret (ECDH)         │
                  │──────────────────────────────────────▶│
                  │◀──────────────────────────────────────│
                  │ Same Shared Secret                    │
                  │                                       │
                  │ Encrypt Message (AES-256)             │
                  │ Sign Message (ECDSA)                  │
                  │──────── Ciphertext + Signature ──────▶│
                  │                                       │
                  │                         Verify Signature
                  │                         Decrypt Message
                  │                                       │
                  │◀──────── Secure Communication ─────────│
```

### Security Achieved

This workflow ensures:

- **Confidentiality** – AES-256 ensures that only the intended recipient can read the message.
- **Authentication** – ECDSA confirms the sender's identity.
- **Integrity** – Any modification of the message is detected during signature verification.
- **Secure Key Exchange** – ECDH establishes a shared secret without transmitting it over the network.

---

# Features

- ECC Public/Private Key Generation
- Key Storage in PEM Format
- Key Loading from PEM Files
- Elliptic Curve Diffie-Hellman (ECDH)
- AES-256-CBC Encryption
- AES-256-CBC Decryption
- ECDSA Digital Signature Generation
- ECDSA Signature Verification
- Message Tampering Detection
- Modular Code Structure

---

# Technologies Used

- C Programming Language
- OpenSSL 3.x
- GCC Compiler
- Make

---

# Cryptographic Algorithms

| Algorithm | Purpose |
|-----------|----------|
| ECC | Public Key Cryptography |
| ECDH | Shared Secret Generation |
| AES-256-CBC | Symmetric Encryption |
| SHA-256 | Message Hashing |
| ECDSA | Digital Signatures |

---

# Project Structure

```text
ECC Project/
│
├── include/
│   ├── ecc_key.h
│   ├── ecc_ecdh.h
│   ├── ecc_encrypt.h
│   ├── ecc_sign.h
│   └── utils.h
│
├── src/
│   ├── ecc_key.c
│   ├── ecc_ecdh.c
│   ├── ecc_encrypt.c
│   ├── ecc_sign.c
│   ├── utils.c
│   └── main.c
│
├── keys/
│   ├── alice_private.pem
│   ├── alice_public.pem
│   ├── bob_private.pem
│   └── bob_public.pem
│
├── .gitignore
├── Makefile
├── README.md
└── requirements.md
```

---

# Module Description

## ecc_key

Responsible for all ECC key management operations.

Functions include:

- Generate ECC key pairs
- Save private keys
- Save public keys
- Load private keys
- Load public keys

---

## ecc_ecdh

Implements Elliptic Curve Diffie-Hellman.

Responsibilities:

- Compute Alice's shared secret
- Compute Bob's shared secret
- Verify both shared secrets are identical

---

## ecc_encrypt

Implements AES-256 encryption.

Responsibilities:

- Generate random IV
- Encrypt plaintext
- Decrypt ciphertext

---

## ecc_sign

Implements ECDSA.

Responsibilities:

- Generate digital signatures
- Verify digital signatures
- Detect message tampering

---

## utils

Contains helper utilities such as:

- Hexadecimal printing
- Buffer display
- Error handling
- Common utility functions

---

# Complete Workflow

```
                 ECC KEY GENERATION
                         │
                         ▼
           Generate Alice & Bob Key Pairs
                         │
                         ▼
                 Save Keys (PEM Files)
                         │
                         ▼
                 Load Keys from Files
                         │
                         ▼
              Perform ECDH Key Exchange
                         │
                         ▼
          Generate Shared Secret (Alice)
                         │
                         ▼
           Generate Shared Secret (Bob)
                         │
                         ▼
             Verify Shared Secrets Match
                         │
                         ▼
           Derive AES-256 Encryption Key
                         │
                         ▼
               Generate Random IV
                         │
                         ▼
                 Encrypt Plaintext
                         │
                         ▼
                Produce Ciphertext
                         │
                         ▼
                 Decrypt Ciphertext
                         │
                         ▼
             Recover Original Message
                         │
                         ▼
               Hash Message (SHA-256)
                         │
                         ▼
            Generate ECDSA Signature
                         │
                         ▼
           Verify Digital Signature
                         │
                         ▼
          Modify Message (Tampering Test)
                         │
                         ▼
       Signature Verification Fails
                         │
                         ▼
         Secure Communication Completed
```

---

# Compilation

Using Makefile

```bash
mingw32-make
```

Manual Compilation

```bash
gcc src/main.c \
src/ecc_key.c \
src/ecc_ecdh.c \
src/ecc_encrypt.c \
src/ecc_sign.c \
src/utils.c \
-Iinclude \
-o ecc_demo \
-lssl \
-lcrypto
```

---

# Running

Linux / MSYS2

```bash
./ecc_demo
```

Windows

```powershell
ecc_demo.exe
```

---

# Sample Output

```
Alice Key Pair Generated.

Bob Key Pair Generated.

Keys saved successfully.

Keys loaded successfully.

Shared Secret MATCHED.

Original Message:
Cryptography Project using ECC, AES and ECDSA.

Ciphertext Generated.

Recovered Message:
Cryptography Project using ECC, AES and ECDSA.

Signature Verified Successfully.

Tampered message rejected successfully.

ECC PROJECT DEMONSTRATION COMPLETED
```

---

# Security Concepts Demonstrated

This project demonstrates the practical implementation of the following security principles:

- Public Key Cryptography
- Symmetric Key Cryptography
- Secure Key Exchange
- Message Confidentiality
- Authentication
- Integrity Verification
- Digital Signatures
- Tamper Detection
- Hybrid Cryptography

---

# Learning Outcomes

Through this project you will understand:

- How ECC key pairs are generated.
- How ECDH derives a shared secret.
- Why Alice and Bob obtain the same shared secret.
- How AES uses the shared secret for encryption.
- How ECDSA signs messages.
- How signatures verify authenticity.
- Why modified messages fail verification.
- How hybrid cryptographic systems work in practice.

---

# Requirements

- GCC Compiler
- OpenSSL 3.x
- GNU Make (optional)

See `requirements.md` for installation instructions.

---

# Notes

- Keys are stored in standard **PEM** format generated by OpenSSL.
- Every execution generates new ECC key pairs and a new shared secret.
- AES uses a fresh random Initialization Vector (IV) for every encryption.
- ECDSA signatures are DER encoded and may vary slightly in size (typically 70–72 bytes), which is expected behavior.

---

# Future Improvements

- Support additional elliptic curves.
- Command-line interface for custom messages.
- File encryption and decryption.
- Secure key derivation using HKDF.
- Authenticated encryption using AES-GCM.
- Benchmarking and performance analysis.
- Cross-platform CMake build support.

---

# Author

**Sagnik Kundu**

B.Tech Computer Science and Engineering (AI & DS)

SASTRA Deemed University

---

# Acknowledgements

- OpenSSL Project
- OpenSSL Documentation
- NIST Elliptic Curve Standards