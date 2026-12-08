CC      = gcc
CFLAGS  = -Wall -Wextra -g
TARGET  = apc
OBJS    = main.o apc.o add.o sub.o mul.o div.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c apc.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
