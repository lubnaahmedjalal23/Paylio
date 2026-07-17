#include <stdio.h>
#include <string.h>

#include "payment_packet_builder.h"
#include "config.h"
#include "session.h"
#include "transaction.h"
#include "crypto.h"

void buildPaymentPacket(
    PaymentPacket *packet,
    const char *merchantUPI,
    float amount)
{
    const Config *cfg = getConfig();

    char packetData[512];

    memset(packet, 0, sizeof(PaymentPacket));

    strcpy(packet->deviceToken, cfg->deviceToken);
    strcpy(packet->sessionToken, sessionGetToken());
    strcpy(packet->senderUPI, cfg->upi);
    strcpy(packet->merchantUPI, merchantUPI);
    strcpy(packet->language, cfg->language);
    strcpy(packet->paymentMethod, "MANUAL");

    generateTimestamp(packet->timestamp);

    packet->amount = amount;

    /*
     * Canonical representation of the packet.
     * Both the watch and the cloud must build
     * this string in exactly the same order.
     */
    snprintf(
        packetData,
        sizeof(packetData),
        "%s|%s|%s|%s|%.2f|%s|%s|%s",
        packet->deviceToken,
        packet->sessionToken,
        packet->senderUPI,
        packet->merchantUPI,
        packet->amount,
        packet->language,
        packet->paymentMethod,
        packet->timestamp
    );

    cryptoGenerateHMAC(
        (const unsigned char *)packetData,
        strlen(packetData),
        cfg->deviceSecret,
        packet->signature
    );

    printf("\n========== PAYMENT PACKET ==========\n");
    printf("Device Token : %s\n", packet->deviceToken);
    printf("Session      : %s\n", packet->sessionToken);
    printf("Sender       : %s\n", packet->senderUPI);
    printf("Merchant     : %s\n", packet->merchantUPI);
    printf("Amount       : %.2f\n", packet->amount);
    printf("Timestamp    : %s\n", packet->timestamp);
    printf("Signature    : %s\n", packet->signature);
    printf("====================================\n");
}