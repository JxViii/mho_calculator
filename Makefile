# MHO damage calculator
#   make        -> build ./mho
#   make run    -> build (if needed) and run
#   make clean  -> remove build files

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -I.

TARGET   := mho
BUILD    := build

# Every .cpp in the project (new characters are picked up automatically)
SRCS     := $(shell find . -name "*.cpp" -not -path "./$(BUILD)/*")
OBJS     := $(SRCS:./%.cpp=$(BUILD)/%.o)
DEPS     := $(OBJS:.o=.d)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

# -MMD -MP: track header dependencies, so editing a .hpp rebuilds what uses it
$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET) $(STATS)

clean:
	rm -rf $(BUILD) $(TARGET)

-include $(DEPS)
