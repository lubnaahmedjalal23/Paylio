#ifndef PAYMENT_ENGINE_H
#define PAYMENT_ENGINE_H

int processPayment(const char *merchant, float amount);
int validateUPI(const char *upi);
#endif