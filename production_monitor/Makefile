CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic
TARGET = production_monitor
SOURCES = main.c input.c analysis.c control.c report.c
HEADERS = common.h input.h analysis.h control.h report.h

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET) -lm

clean:
	rm -f $(TARGET) $(TARGET).exe *.o
