
# Elliptic Curve Cryptography using OpenSSL in C
# Makefile


CC = gcc

TARGET = ecc_demo

SRC = \
	src/main.c \
	src/ecc_key.c \
	src/ecc_ecdh.c \
	src/ecc_encrypt.c \
	src/ecc_sign.c \
	src/utils.c

INCLUDE = -Iinclude

LIBS = -lssl -lcrypto

CFLAGS = -Wall -Wextra


all: $(TARGET)

$(TARGET):
	$(CC) $(CFLAGS) $(SRC) $(INCLUDE) -o $(TARGET) $(LIBS)

clean:
ifeq ($(OS),Windows_NT)
	del /Q $(TARGET).exe 2>nul || exit 0
	del /Q *.o 2>nul || exit 0
else
	rm -f $(TARGET) *.o
endif

run: all
ifeq ($(OS),Windows_NT)
	$(TARGET).exe
else
	./$(TARGET)
endif

.PHONY: all clean run