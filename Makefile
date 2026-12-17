CXX = g++
CPPFLAGS += -Iinclude -Iinclude/models -Iinclude/manager
CXXFLAGS ?= -std=c++17 -Wall -Wextra
CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8
DEPFLAGS := -MMD -MP

TARGET    := qlnt.exe
BUILD_DIR := build
SOURCES   := $(wildcard src/*.cpp src/manager/*.cpp src/models/*.cpp)
OBJECTS   := $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))
DEPS      := $(OBJECTS:.o=.d)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

$(BUILD_DIR)/%.o: src/%.cpp
ifeq ($(OS),Windows_NT)
	@cmd /c "if not exist $(subst /,\,$(@D)) mkdir $(subst /,\,$(@D))"
else
	@mkdir -p $(@D)
endif
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

-include $(DEPS)

ifeq ($(OS),Windows_NT)
clean:
	cmd /c "if exist $(BUILD_DIR) rmdir /S /Q $(BUILD_DIR)"
	cmd /c "if exist $(TARGET) del /Q $(TARGET)"
else
clean:
	rm -rf $(BUILD_DIR) $(TARGET)
endif
