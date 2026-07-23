# Requirements

This project is developed in **C** using the **OpenSSL** cryptographic library. Ensure the following software and libraries are installed before building the project.

---

# Software Requirements

| Software | Version |
|----------|---------|
| Operating System | Windows 10/11 or Linux |
| GCC Compiler | GCC 10 or later |
| OpenSSL | OpenSSL 3.x |
| GNU Make | Latest Version (Optional but Recommended) |

---

# Required Libraries

- OpenSSL
- libssl
- libcrypto

---

# Installation

## Windows (MSYS2 - UCRT64)

Install GCC

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc
```

Install OpenSSL

```bash
pacman -S mingw-w64-ucrt-x86_64-openssl
```

Install Make

```bash
pacman -S mingw-w64-ucrt-x86_64-make
```

---

## Ubuntu / Debian

Update packages

```bash
sudo apt update
```

Install compiler and OpenSSL

```bash
sudo apt install build-essential libssl-dev make
```

---

# Verify Installation

Check GCC

```bash
gcc --version
```

Check OpenSSL

```bash
openssl version
```

Check Make

```bash
mingw32-make --version
```

---

# Project Dependencies

The project uses the following OpenSSL modules:

- ECC (Elliptic Curve Cryptography)
- ECDH (Elliptic Curve Diffie-Hellman)
- ECDSA (Elliptic Curve Digital Signature Algorithm)
- EVP (AES Encryption/Decryption)
- PEM (Key Storage)
- RAND (Random IV Generation)
- SHA-256 (Hashing)
