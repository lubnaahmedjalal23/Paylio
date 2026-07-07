CC = gcc

CFLAGS = -Wall -Wextra -Iinclude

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
src/services/security/security.c \
src/services/payment/payment.c \
src/services/payment/payment_engine.c \
src/services/transaction/transaction.c \
src/hal/input/input.c \
src/hal/voice/voice.c \
src/hal/haptic/haptic.c


all:
	$(CC) $(SRC) $(CFLAGS) -o $(TARGET)

clean:
	rm -f $(TARGET)