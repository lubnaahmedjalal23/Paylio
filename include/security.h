#ifndef SECURITY_H
#define SECURITY_H

void generateDeviceToken(char token[]);

int verifyFingerprint(const char *input);

#endif