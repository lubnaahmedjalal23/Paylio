#ifndef PAYMENT_PACKET_H
#define PAYMENT_PACKET_H


#define PAYMENT_METHOD_LENGTH 16
#define TOKEN_LENGTH          32
#define UPI_LENGTH            64
#define LANGUAGE_LENGTH       8
#define TIMESTAMP_LENGTH      32
#define SIGNATURE_LENGTH      65


typedef struct
{
    char deviceToken[TOKEN_LENGTH];

    char sessionToken[TOKEN_LENGTH];

    char senderUPI[UPI_LENGTH];

    char merchantUPI[UPI_LENGTH];

    float amount;

    char language[LANGUAGE_LENGTH];

    char paymentMethod[PAYMENT_METHOD_LENGTH];

    char timestamp[TIMESTAMP_LENGTH];
    /*
       HMAC-SHA256 signature

       Created using:
       Device Secret + Packet Data
    */
    char signature[SIGNATURE_LENGTH];


} PaymentPacket;


#endif