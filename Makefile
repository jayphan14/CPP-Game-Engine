CXX      ?= g++
CXXFLAGS ?= -std=c++20 -Wall -Wextra -g
LDFLAGS  ?= -lncurses

# Homebrew ncurses on Apple Silicon
ifneq ($(wildcard /opt/homebrew/opt/ncurses/include/.),)
  CXXFLAGS += -I/opt/homebrew/opt/ncurses/include
  LDFLAGS  := -L/opt/homebrew/opt/ncurses/lib $(LDFLAGS)
endif

SRC_DIR := src
BUILD_DIR := build
TARGET := $(BUILD_DIR)/breakout

SRCS := $(wildcard $(SRC_DIR)/*.cc)
OBJS := $(patsubst $(SRC_DIR)/%.cc,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all run snapshot clean

all: $(TARGET)

$(TARGET): $(OBJS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cc | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	@mkdir -p $@

run: $(TARGET)
	./$(TARGET)

snapshot: $(TARGET)
	./$(TARGET) --snapshot 12

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPS)
