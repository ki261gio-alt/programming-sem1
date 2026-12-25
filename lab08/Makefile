CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Iinclude
LDFLAGS =

TARGET  = devicedb
SRCS    = src/gnss.c src/storage.c src/analysis.c src/main.c
OBJS    = $(patsubst src/%.c,build/%.o,$(SRCS))

.PHONY: all clean debug run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

build/%.o: src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

debug: CFLAGS += -DDEBUG -g -O0
debug: clean all

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build $(TARGET) $(TARGET).exe