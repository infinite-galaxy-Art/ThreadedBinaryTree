/**
 * 线索二叉树 (Threaded Binary Tree) - 演示程序
 *
 * 本程序演示线索二叉树的以下操作：
 *   1. 从层序序列构建二叉树
 *   2. 中序线索化
 *   3. 基于线索的遍历（O(1)额外空间）
 *   4. 查找前驱和后继
 *   5. 与前序+中序序列构建方式的比较
 *
 * 编译: g++ -std=c++17 -O2 main.cpp -o threaded_tree_demo
 * 运行: ./threaded_tree_demo
 */

#include "threaded_binary_tree.h"
#include <iostream>
#include <cassert>
#include <string>
#include <iomanip>

// ============================================================
// 辅助函数：打印向量
// ============================================================
template <typename T>
void print_vector(const std::string& label, const std::vector<T>& vec) {
    std::cout << std::left << std::setw(20) << label << ": ";
    if (vec.empty()) {
        std::cout << "(空)";
    }
    for (size_t i = 0; i < vec.size(); ++i) {
        if (i > 0) std::cout << " ";
        std::cout << vec[i];
    }
    std::cout << std::endl;
}

// ============================================================
// 分隔线
// ============================================================
void print_section(const std::string& title) {
    std::cout << "\n"
              << "╔═══════════════════════════════════════════════════╗\n"
              << "║  " << std::left << std::setw(48) << title << "║\n"
              << "╚═══════════════════════════════════════════════════╝\n";
}

// ============================================================
// 演示 1：基本操作
// ============================================================
void demo_basic_operations() {
    print_section("演示 1：基本操作（构建 → 线索化 → 遍历 → 查找）");

    // 构建二叉树
    // 层序: A B C D E F G # # H # # # # # #
    // 对应的树:
    //           A
    //         /   \
    //        B     C
    //       / \   / \
    //      D   E F   G
    //         /
    //        H
    std::cout << "\n📌 构建二叉树（层序输入）:\n";
    std::vector<char> level_order = {'A', 'B', 'C', 'D', 'E', 'F', 'G',
                                      '#', '#', 'H', '#', '#', '#', '#', '#'};

    ThreadedBinaryTree<char> tree;
    tree.build_from_level_order(level_order, '#');

    std::cout << "构建完成，共 " << tree.size() << " 个结点，高度 = " << tree.height() << "\n";
    tree.print_tree();

    // 常规遍历（线索化前）
    std::cout << "📌 线索化前的常规递归遍历:\n";
    print_vector("前序遍历 (递归)", tree.recursive_preorder());
    print_vector("中序遍历 (递归)", tree.recursive_inorder());
    print_vector("后序遍历 (递归)", tree.recursive_postorder());

    // 中序线索化
    std::cout << "\n📌 执行中序线索化...\n";
    tree.in_thread();
    std::cout << "中序线索化完成！\n";
    tree.print_tree();

    // 基于线索的中序遍历
    std::cout << "📌 基于线索的中序遍历:\n";
    auto inorder_threaded = tree.inorder_traversal();
    print_vector("中序遍历 (线索)", inorder_threaded);

    // 验证：递归遍历结果应该和线索遍历一致
    auto inorder_recursive = tree.recursive_inorder();
    assert(inorder_threaded == inorder_recursive);
    std::cout << "✅ 验证通过：线索遍历结果与递归遍历一致！\n";

    // 查找前驱和后继
    std::cout << "\n📌 查找前驱和后继（基于中序线索）:\n";

    // 找到结点 E
    auto* node_e = tree.find('E');
    if (node_e != nullptr) {
        auto* pred = tree.inorder_predecessor(node_e);
        auto* succ = tree.inorder_successor(node_e);

        std::cout << "  结点 E 的前驱: "
                  << (pred ? std::string(1, pred->data) : "无") << "\n";
        std::cout << "  结点 E 的后继: "
                  << (succ ? std::string(1, succ->data) : "无") << "\n";
        // 中序: D B H E A F C G
        // E 的前驱 = H, E 的后继 = A
    }

    auto* node_a = tree.find('A');
    if (node_a != nullptr) {
        auto* pred = tree.inorder_predecessor(node_a);
        auto* succ = tree.inorder_successor(node_a);
        std::cout << "  结点 A 的前驱: "
                  << (pred ? std::string(1, pred->data) : "无") << "\n";
        std::cout << "  结点 A 的后继: "
                  << (succ ? std::string(1, succ->data) : "无") << "\n";
        // 中序: D B H E A F C G
        // A 的前驱 = E, A 的后继 = F
    }
}

// ============================================================
// 演示 2：前序线索化
// ============================================================
void demo_preorder_threading() {
    print_section("演示 2：前序线索化与遍历");

    // 构建同样的树
    std::vector<char> level_order = {'A', 'B', 'C', 'D', 'E', 'F', 'G',
                                      '#', '#', 'H', '#', '#', '#', '#', '#'};
    ThreadedBinaryTree<char> tree;
    tree.build_from_level_order(level_order, '#');

    std::cout << "📌 执行前序线索化...\n";
    tree.pre_thread();
    std::cout << "前序线索化完成！\n";
    tree.print_tree();

    std::cout << "📌 基于线索的前序遍历:\n";
    auto preorder_threaded = tree.preorder_traversal();
    print_vector("前序遍历 (线索)", preorder_threaded);

    auto preorder_recursive = tree.recursive_preorder();
    print_vector("前序遍历 (递归)", preorder_recursive);

    assert(preorder_threaded == preorder_recursive);
    std::cout << "✅ 验证通过：前序线索遍历结果与递归遍历一致！\n";
}

// ============================================================
// 演示 3：后序线索化
// ============================================================
void demo_postorder_threading() {
    print_section("演示 3：后序线索化");

    std::vector<char> level_order = {'A', 'B', 'C', 'D', 'E', 'F', 'G',
                                      '#', '#', 'H', '#', '#', '#', '#', '#'};
    ThreadedBinaryTree<char> tree;
    tree.build_from_level_order(level_order, '#');

    std::cout << "📌 执行后序线索化...\n";
    tree.post_thread();
    std::cout << "后序线索化完成！\n";
    tree.print_tree();

    // 后序线索化后没有简单的非递归遍历（需要父指针或栈）
    // 但递归遍历仍然可用
    auto postorder = tree.recursive_postorder();
    print_vector("后序遍历 (递归)", postorder);
    std::cout << "注：后序线索树进行非递归遍历需要父指针（此处略）\n";
}

// ============================================================
// 演示 4：从前序+中序构建
// ============================================================
void demo_build_from_pre_in() {
    print_section("演示 4：从前序+中序序列构建");

    // 前序: A B D E H C F G
    // 中序: D B H E A F C G
    std::vector<char> preorder  = {'A', 'B', 'D', 'E', 'H', 'C', 'F', 'G'};
    std::vector<char> inorder   = {'D', 'B', 'H', 'E', 'A', 'F', 'C', 'G'};

    ThreadedBinaryTree<char> tree;
    if (tree.build_from_pre_in(preorder, inorder)) {
        std::cout << "构建成功！共 " << tree.size() << " 个结点\n";
        tree.print_tree();

        // 线索化并遍历
        tree.in_thread();
        print_vector("中序遍历 (线索)", tree.inorder_traversal());

        assert(tree.inorder_traversal() == inorder);
        std::cout << "✅ 验证通过：中序线索遍历结果与输入的中序序列一致！\n";
    } else {
        std::cout << "❌ 构建失败\n";
    }
}

// ============================================================
// 演示 5：算法对比
// ============================================================
void demo_algorithm_comparison() {
    print_section("演示 5：线索遍历 vs 递归遍历（算法对比）");

    std::cout << "\n┌─────────────────────────────────────────────────────────┐\n";
    std::cout << "│              线索遍历 vs 递归遍历                       │\n";
    std::cout << "├────────────────┬────────────────┬───────────────────────┤\n";
    std::cout << "│     特性       │   递归遍历     │     线索遍历          │\n";
    std::cout << "├────────────────┼────────────────┼───────────────────────┤\n";
    std::cout << "│ 额外空间       │ O(h) ~ O(n)   │ O(1)                  │\n";
    std::cout << "│ 递归栈         │ 有            │ 无                    │\n";
    std::cout << "│ 栈溢出风险     │ 深层树有      │ 无                    │\n";
    std::cout << "│ 修改操作       │ 不需要        │ 需要线索化预处理      │\n";
    std::cout << "│ 适用场景       │ 通用          │ 频繁遍历，深层树      │\n";
    std::cout << "└────────────────┴────────────────┴───────────────────────┘\n";

    std::cout << "\n💡 结论：\n";
    std::cout << "   - 如果二叉树需要被频繁遍历，线索化可以节省大量空间和时间。\n";
    std::cout << "   - 线索二叉树的遍历不需要递归或栈，空间复杂度为 O(1)。\n";
    std::cout << "   - 对于深度较大的树，线索遍历避免了栈溢出的风险。\n";
    std::cout << "   - 缺点：插入和删除操作稍复杂，需要维护线索。\n";
}

// ============================================================
// 演示 6：中序线索树插入
// ============================================================
void demo_insert() {
    print_section("演示 6：中序线索树中插入结点");

    // 创建简单树: A(B, C)
    std::vector<char> level_order = {'A', 'B', 'C', '#', '#', '#', '#'};
    ThreadedBinaryTree<char> tree;
    tree.build_from_level_order(level_order, '#');

    std::cout << "原始树:\n";
    tree.print_tree();

    tree.in_thread();
    std::cout << "中序线索化后:\n";
    tree.print_tree();
    print_vector("中序遍历", tree.inorder_traversal());

    // 在 B 的左边插入 X
    std::cout << "\n📌 在 B 的左孩子位置插入 X...\n";
    if (tree.insert_inorder('B', 'X', true)) {
        std::cout << "插入成功！\n";
        tree.print_tree();
        print_vector("中序遍历", tree.inorder_traversal());
        // 中序原来是 B A C
        // B 的前驱插入 X，X 成为 B 的左孩子
        // 新中序: X B A C
    } else {
        std::cout << "插入失败（可能该位置已有孩子）\n";
    }

    // 在 C 的右边插入 Y
    std::cout << "\n📌 在 C 的右孩子位置插入 Y...\n";
    if (tree.insert_inorder('C', 'Y', false)) {
        std::cout << "插入成功！\n";
        tree.print_tree();
        print_vector("中序遍历", tree.inorder_traversal());
        // 新中序: X B A C Y
    } else {
        std::cout << "插入失败（可能该位置已有孩子）\n";
    }
}

// ============================================================
// 主函数
// ============================================================
int main() {
    std::cout << "\n";
    std::cout << "╔══════════════════════════════════════════════════════════╗\n";
    std::cout << "║         线索二叉树 (Threaded Binary Tree)               ║\n";
    std::cout << "║         完整实现与演示程序                               ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════╝\n";

    try {
        demo_basic_operations();
        demo_preorder_threading();
        demo_postorder_threading();
        demo_build_from_pre_in();
        demo_insert();
        demo_algorithm_comparison();
    } catch (const std::exception& e) {
        std::cerr << "❌ 发生异常: " << e.what() << std::endl;
        return 1;
    }

    std::cout << "\n╔══════════════════════════════════════════════════════════╗\n";
    std::cout << "║              🎉 所有演示完成！                           ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════╝\n\n";

    return 0;
}
