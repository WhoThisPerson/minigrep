CC     = gcc
CFLAGS = -Wall -Wextra -std=gnu11 -Iinclude

TARGET = minigrep
SRCS   = $(wildcard src/*.c)

ifdef DEBUG
CFLAGS += -g -O0 -DDEBUG -DCOLOR -DERROR -DSUCCESS -DWARN -DINFO
endif

# OS detection
ifeq ($(OS),Windows_NT)
    RM = del /Q
    EXE = .exe
else
    RM = rm -f
    EXE =
endif

$(TARGET)$(EXE): $(SRCS)
	$(CC) $(CFLAGS) -o $@ $(SRCS)

.PHONY: clean debug

clean:
	$(RM) $(TARGET)$(EXE)

debug:
	$(MAKE) DEBUG=1