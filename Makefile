CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wsign-compare
LDFLAGS := -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

SRC_DIR := src
BUILD_DIR := build
TARGET := program

# لیست تمام فایل‌های منبع
SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
# تبدیل فایل‌های منبع به فایل‌های شی
OBJECTS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))

# هدف پیش‌فرض
all: $(BUILD_DIR) $(TARGET)

# ایجاد پوشه build اگر وجود ندارد
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# لینک نهایی
$(TARGET): $(OBJECTS)
	$(CXX) $^ -o $@ $(LDFLAGS)

# قاعده برای کامپایل فایل‌های منبع
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# تمیز کردن فایل‌های ساخت
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all clean