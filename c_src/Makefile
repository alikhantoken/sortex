ERL_INCLUDE := $(shell erl -eval 'io:format("~s/erts-~s/include",[code:root_dir(),erlang:system_info(version)])' -s init stop -noshell)
CFLAGS += -I$(ERL_INCLUDE) -fPIC -O3 -std=c11 -Wall -Wextra -pedantic
LDFLAGS += -shared

OBJECTS_DIRECTORY := objects
TARGET  := ../priv/sortex_nif.so

SOURCES := $(wildcard *.c)
OBJECTS := $(patsubst %.c, $(OBJECTS_DIRECTORY)/%.o, $(SOURCES))
DEPS := $(OBJECTS:.o=.d)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^

$(OBJECTS_DIRECTORY)/%.o: %.c | $(OBJECTS_DIRECTORY)
	$(CC) $(CFLAGS) -MMD -MP -c -o $@ $<

$(OBJECTS_DIRECTORY):
	mkdir -p $(OBJECTS_DIRECTORY)

clean:
	$(RM) -r $(OBJECTS_DIRECTORY) $(TARGET)

-include $(DEPS)
