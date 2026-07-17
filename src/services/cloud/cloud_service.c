#include "cloud_service.h"
#include "network.h"

int cloudRegisterUser(
    const char *name,
    const char *upi,
    const char *fingerprint,
    const char *language,
    const char *provider,
    const char *deviceToken,
    const char *deviceSecret,
    char *response)
{
    return networkRegister(
        name,
        upi,
        fingerprint,
        language,
        provider,
        deviceToken,
        deviceSecret,
        response
    );
}

int cloudVerifyMerchant(
    const char *merchantUPI,
    char *response)
{
    return networkVerifyMerchant(
        merchantUPI,
        response
    );
}

int cloudSendPayment(
    Transaction *tx,
    char *response)
{
    return networkSendPayment(
        tx->senderUPI,
        tx->merchantUPI,
        tx->amount,
        tx->provider,
        tx->deviceToken,
        tx->sessionToken,
        tx->signature,
        response
    );
}