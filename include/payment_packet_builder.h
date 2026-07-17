#ifndef PAYMENT_PACKET_BUILDER_H
#define PAYMENT_PACKET_BUILDER_H

#include "payment_packet.h"

void buildPaymentPacket(
    PaymentPacket *packet,
    const char *merchantUPI,
    float amount
);

#endif