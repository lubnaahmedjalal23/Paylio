CC = gcc

CFLAGS = -Wall -Wextra -Iinclude

TARGET = build/paylio

SRC = \
src/main.c \
src/boot/boot.c \
src/ui/ui.c \
src/state/state.c \
src/services/logger/logger.c \
src/services/config/config.c


all:
	$(CC) $(SRC) $(CFLAGS) -o $(TARGET)

clean:
	rm -f $(TARGET)