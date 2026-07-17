#ifndef NETWORK_H
#define NETWORK_H

int networkConnect(void);

int networkStartSession(
    const char *sessionToken,
    const char *userUPI,
    const char *deviceToken,
    char *response
);

int networkRefreshSession(
    const char *sessionToken,
    char *response
);

int networkEndSession(
    const char *sessionToken,
    char *response
);

void networkDisconnect(void);

/* ---------------- Merchant ---------------- */

int networkVerifyMerchant(
    const char *merchantUPI,
    char *response
);

/* ---------------- Registration ---------------- */

int networkRegister(
    const char *name,
    const char *upi,
    const char *fingerprint,
    const char *language,
    const char *provider,
    const char *deviceToken,
    const char *deviceSecret,
    char *response
);

/* ---------------- Session ---------------- */

int networkCreateSession(
    const char *sessionToken,
    const char *userUPI,
    const char *deviceToken,
    char *response
);

/* ---------------- Payment ---------------- */

int networkSendPayment(
    const char *senderUPI,
    const char *merchantUPI,
    float amount,
    const char *provider,
    const char *deviceToken,
    const char *sessionToken,
    const char *signature,
    char *response
);

#endif