#ifndef FINGERPRINT_H
#define FINGERPRINT_H

#define MAX_FINGERPRINT 32

void fingerprintRegister(const char *finger);

int fingerprintVerify(const char *finger);

void fingerprintResetAttempts(void);

int fingerprintIsLocked(void);

#endif