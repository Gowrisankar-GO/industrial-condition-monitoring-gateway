CC = gcc

CFLAGS = -Wall -Wextra -Iinclude

TARGET = build/icmg

TEST_TARGET = build/test_icmg

COMMON_SOURCES = src/config/config.c src/config/monitor.c src/sensor/sensor.c src/monitor/monitor.c

SOURCES = $(COMMON_SOURCES) src/main.c

TEST_SOURCES = $(COMMON_SOURCES) tests/monitor/test_monitor.c

regular: $(TARGET) 

test: $(TEST_TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

$(TEST_TARGET): $(TEST_SOURCES)
	$(CC) $(CFLAGS) $(TEST_SOURCES) -o $(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)

run: regular
	./$(TARGET)

run_test: test
	./$(TEST_TARGET)

all: $(TARGET) $(TEST_TARGET)
	./$(TEST_TARGET)
	./$(TARGET)

.PHONY: all test clean
