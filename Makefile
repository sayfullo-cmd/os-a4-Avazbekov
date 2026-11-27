CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
TARGET = avtowash
SOURCES = main.c core.c

all: $(TARGET)

$(TARGET): $(SOURCES) core.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) avtowash.exe bookings.txt

.PHONY: all run clean
