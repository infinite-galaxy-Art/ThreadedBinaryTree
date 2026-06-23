# 线索二叉树 (Threaded Binary Tree)

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Language: C++17](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)](https://en.cppreference.com/)

一个完整的 C++ 线索二叉树模板实现，支持中序、前序、后序线索化及 O(1) 空间复杂度的遍历。

## 什么是线索二叉树？

在普通二叉树中，含有 n 个结点的二叉链表有 n+1 个空指针域。线索二叉树利用这些空指针域，存放指向结点在某种遍历次序下的**前驱**和**后继**结点的指针——这些附加的指针称为**"线索"**。

### 优势

| 特性 | 递归遍历 | 线索遍历 |
|------|---------|---------|
| 额外空间 | O(h) ~ O(n) | **O(1)** |
| 递归栈 | 需要 | **不需要** |
| 栈溢出风险 | 深层树有风险 | **无风险** |
| 适用场景 | 通用 | **频繁遍历、深层树** |

## 项目结构

```
.
├── threaded_binary_tree.h    # 头文件（含模板声明）
├── threaded_binary_tree.cpp  # 实现文件（模板实现）
├── main.cpp                  # 演示程序
├── Makefile                  # Linux/Mac 构建
├── CMakeLists.txt            # 跨平台构建
└── README.md                 # 本文件
```

## 快速开始

### 编译运行

**Linux / macOS:**

```bash
make
./threaded_tree_demo
```

**Windows (MinGW):**

```bash
mingw32-make
./threaded_tree_demo.exe
```

**CMake (跨平台):**

```bash
mkdir build && cd build
cmake ..
cmake --build .
./threaded_tree_demo
```

**手动编译:**

```bash
g++ -std=c++17 -O2 main.cpp -o threaded_tree_demo
```

### 运行输出示例

```
╔══════════════════════════════════════════════════════════╗
║         线索二叉树 (Threaded Binary Tree)               ║
║         完整实现与演示程序                               ║
╚══════════════════════════════════════════════════════════╝

╔══════════════════════════════════════════════════════════╗
║  演示 1：基本操作（构建 → 线索化 → 遍历 → 查找）        ║
╚══════════════════════════════════════════════════════════╝

📌 构建二叉树（层序输入）:
构建完成，共 7 个结点，高度 = 4
...
```

## API 文档

### 构建二叉树

```cpp
ThreadedBinaryTree<char> tree;

// 方式 1: 层序序列构建（# 表示空结点）
std::vector<char> seq = {'A', 'B', 'C', '#', '#', '#', '#'};
tree.build_from_level_order(seq, '#');

// 方式 2: 前序 + 中序序列构建
std::vector<char> pre  = {'A', 'B', 'D', 'E', 'C'};
std::vector<char> in   = {'D', 'B', 'E', 'A', 'C'};
tree.build_from_pre_in(pre, in);
```

### 线索化

```cpp
tree.in_thread();   // 中序线索化
tree.pre_thread();  // 前序线索化
tree.post_thread(); // 后序线索化
```

### 基于线索的遍历（O(1) 空间）

```cpp
// 中序遍历（无需递归和栈！）
std::vector<char> result = tree.inorder_traversal();

// 前序遍历
std::vector<char> result = tree.preorder_traversal();
```

### 查找前驱与后继

```cpp
auto* node = tree.find('E');
auto* pred = tree.inorder_predecessor(node);  // 中序前驱
auto* succ = tree.inorder_successor(node);    // 中序后继
auto* pre_succ = tree.preorder_successor(node); // 前序后继
```

### 插入结点

```cpp
// 在中序线索树中插入
tree.insert_inorder('B', 'X', true);   // X 作为 B 的左孩子
tree.insert_inorder('B', 'Y', false);  // Y 作为 B 的右孩子
```

## 核心算法

### 中序线索化

```
in_threading(node, pre):
    1. 递归线索化左子树
    2. 如果 node->left == nullptr:
           node->ltag = true
           node->left = pre       // 建立前驱线索
    3. 如果 pre != nullptr 且 pre->right == nullptr:
           pre->rtag = true
           pre->right = node      // 建立后继线索
    4. pre = node
    5. 递归线索化右子树
```

### 基于线索的中序遍历

```
inorder_traversal():
    1. cur = 最左下的结点（中序第一个结点）
    2. while cur != nullptr:
           a. 访问 cur
           b. 如果 cur->rtag == true:
                  cur = cur->right  // 沿后继线索走
              否则:
                  cur = cur->right 的最左下结点
```

## 复杂度分析

| 操作 | 时间复杂度 | 空间复杂度 |
|------|-----------|-----------|
| 构建 | O(n) | O(n) |
| 线索化 | O(n) | O(h) 递归栈 |
| 线索遍历 | O(n) | **O(1)** |
| 查找前驱/后继 | O(h) 最坏 | O(1) |
| 插入 | O(h) + O(1) | O(1) |

## 许可证

MIT License

## 参考资料

- 《数据结构（C语言版）》— 严蔚敏
- [Threaded binary tree - Wikipedia](https://en.wikipedia.org/wiki/Threaded_binary_tree)
