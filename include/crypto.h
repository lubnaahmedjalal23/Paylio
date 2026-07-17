#ifndef CRYPTO_H
#define CRYPTO_H

#include <stddef.h>

#define DEVICE_SECRET_LENGTH 65
#define HMAC_HEX_LENGTH      65

void generateDeviceSecret(char *secret);

/* Generate HMAC-SHA256 in hexadecimal */
int cryptoGenerateHMAC(
    const unsigned char *data,
    size_t dataLength,
    const char *secret,
    char *outputHex
);

#endif