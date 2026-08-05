cat << 'EOF' > Makefile
CC = gcc
CFLAGS = -Wall -Wextra -g

TARGET = allocator_test
SRCS = allocator.c mainallocator.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c allocator.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
EOF