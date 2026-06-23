# ============================================================
# 线索二叉树 - Makefile
# ============================================================

CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -pedantic

TARGET   := threaded_tree_demo
SRCS     := main.cpp
HEADERS  := threaded_binary_tree.h threaded_binary_tree.cpp

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)
	@echo "✅ 编译完成: ./$(TARGET)"

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe
	@echo "🧹 清理完成"
