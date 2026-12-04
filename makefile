CC     = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = hospital
OBJS   = main.o patient.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

main.o: main.c patient.h
	$(CC) $(CFLAGS) -c main.c

patient.o: patient.c patient.h
	$(CC) $(CFLAGS) -c patient.c

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
