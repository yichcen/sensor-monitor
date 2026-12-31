CC = gcc
CFLAGS = -Wall -Wextra -Werror -g -std=c11 -Iinclude
TARGET = sensor_v0
SRCS = src/main.c src/ring_buffer.c

all: $(TARGET)

$(TARGET): $(SRCS) include/ring_buffer.h Makefile
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
