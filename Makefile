CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2

SRC_DIR = src
BUILD_DIR = build
TARGET = UTBank

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS = $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

test: $(TARGET)
	@for dir in tests/*; do \
		name=$$(basename $$dir); \
		data=csv; [ -f $$dir/clients.csv ] && data=$$dir; \
		./$(TARGET) $$data/clients.csv $$data/accounts.csv < $$dir/$$name.in | diff -q - $$dir/$$name.out > /dev/null \
			&& echo "$$name passed" || { echo "$$name failed"; exit 1; }; \
	done

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

-include $(DEPS)

.PHONY: all test clean
