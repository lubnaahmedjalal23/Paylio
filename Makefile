CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -Iinclude

TARGET = build/paylio

SRC = \
src/main.c \
src/boot/boot.c \
src/state/state.c \
src/ui/ui.c \
src/ui/setup.c \
src/ui/home.c \
src/ui/language.c \
src/ui/profile.c \
src/ui/settings.c \
src/ui/history.c \
src/services/logger/logger.c \
src/services/config/config.c \
src/services/auth/auth.c \
src/services/auth/fingerprint.c \
src/services/security/security.c \
src/services/payment/payment.c \
src/services/payment/payment_engine.c \
src/services/transaction/transaction.c \
src/services/network/network.c \
src/services/payment/psp.c \
src/services/session/session.c \
src/services/cloud/cloud_service.c \
src/services/payment_packet/payment_packet.c \
src/security/crypto.c \
src/hal/input/input.c \
src/hal/haptic/haptic.c \
src/hal/voice/voice.c \
src/hal/voice/voice_en.c \
src/hal/voice/voice_hi.c \
src/hal/voice/voice_ur.c \
src/hal/voice/voice_te.c 



all:
	$(CC) $(SRC) $(CFLAGS) -lcurl -lcrypto -o $(TARGET)

clean:
	rm -f $(TARGET)