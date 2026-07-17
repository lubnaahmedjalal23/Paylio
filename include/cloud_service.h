#ifndef CLOUD_SERVICE_H
#define CLOUD_SERVICE_H

#include "transaction.h"

int cloudRegisterUser(

    const char *name,

    const char *upi,

    const char *fingerprint,

    const char *language,

    const char *provider,

    const char *deviceToken,

    const char *deviceSecret,

    char *response

);

int cloudVerifyMerchant(
    const char *merchantUPI,
    char *response
);

int cloudSendPayment(
    Transaction *tx,
    char *response
);

#endif