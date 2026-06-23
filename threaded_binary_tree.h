#ifndef THREADED_BINARY_TREE_H
#define THREADED_BINARY_TREE_H

#include <iostream>
#include <functional>
#include <vector>
#include <string>

/**
 * 线索二叉树 (Threaded Binary Tree)
 *
 * 利用二叉链表的空指针域存放指向结点在某种遍历次序下的前驱和后继结点的指针。
 * 这种附加的指针称为"线索"，加上了线索的二叉链表称为线索链表，
 * 相应的二叉树称为线索二叉树。
 *
 * 线索化过程就是在遍历过程中修改空指针的过程。
 */

// ============================================================
// 结点结构
// ============================================================
template <typename T>
struct ThreadedNode {
    T data;
    ThreadedNode<T>* left;
    ThreadedNode<T>* right;
    bool ltag;  // false: left指向左孩子; true: left指向前驱线索
    bool rtag;  // false: right指向右孩子; true: right指向后继线索

    ThreadedNode(const T& val)
        : data(val), left(nullptr), right(nullptr), ltag(false), rtag(false) {}
};

// ============================================================
// 线索二叉树类
// ============================================================
template <typename T>
class ThreadedBinaryTree {
public:
    // ========== 构造函数与析构函数 ==========
    ThreadedBinaryTree();
    ~ThreadedBinaryTree();

    // ========== 构建 ==========
    /**
     * 根据"前序+中序"序列构建二叉树
     * 注意：序列中不要有重复值
     * @param preorder  前序遍历序列
     * @param inorder   中序遍历序列
     * @return 构建成功返回 true
     */
    bool build_from_pre_in(const std::vector<T>& preorder,
                           const std::vector<T>& inorder);

    /**
     * 根据广义表表达式构建二叉树
     * 例如: "A(B(D,E),C(F))" 表示:
     *        A
     *       / \
     *      B   C
     *     / \ /
     *    D  E F
     * @param expression 广义表字符串
     * @return 构建成功返回 true
     */
    bool build_from_expression(const std::string& expression);

    /**
     * 手动插入创建二叉树
     * 按层序输入，'#' 或特殊值表示空结点
     * @param seq 层序遍历序列
     * @param null_marker 表示空结点的标记值
     */
    void build_from_level_order(const std::vector<T>& seq, const T& null_marker);

    // ========== 线索化 ==========
    /**
     * 中序线索化
     * 线索化后可以通过后继线索进行中序遍历，无需递归和栈
     */
    void in_thread();

    /**
     * 前序线索化
     */
    void pre_thread();

    /**
     * 后序线索化
     */
    void post_thread();

    // ========== 遍历 ==========
    /**
     * 基于线索的中序遍历（非递归，O(1)额外空间）
     */
    std::vector<T> inorder_traversal() const;

    /**
     * 基于线索的前序遍历（非递归，O(1)额外空间）
     */
    std::vector<T> preorder_traversal() const;

    /**
     * 常规中序遍历（递归，用于验证和对比）
     */
    std::vector<T> recursive_inorder() const;

    /**
     * 常规前序遍历（递归）
     */
    std::vector<T> recursive_preorder() const;

    /**
     * 常规后序遍历（递归）
     */
    std::vector<T> recursive_postorder() const;

    // ========== 查找 ==========
    /**
     * 在中序线索树中查找结点 p 的前驱
     * @param p 当前结点指针
     * @return 前驱结点指针，无前驱返回 nullptr
     */
    ThreadedNode<T>* inorder_predecessor(ThreadedNode<T>* p) const;

    /**
     * 在中序线索树中查找结点 p 的后继
     * @param p 当前结点指针
     * @return 后继结点指针，无后继返回 nullptr
     */
    ThreadedNode<T>* inorder_successor(ThreadedNode<T>* p) const;

    /**
     * 在前序线索树中查找结点 p 的后继
     */
    ThreadedNode<T>* preorder_successor(ThreadedNode<T>* p) const;

    // ========== 修改 ==========
    /**
     * 在中序线索二叉树中插入结点
     * @param parent_data 父结点数据
     * @param child_data  新结点数据
     * @param as_left     作为左孩子（true）还是右孩子（false）
     * @return 插入成功返回 true
     */
    bool insert_inorder(const T& parent_data, const T& child_data, bool as_left);

    /**
     * 查找数据为 target 的结点
     * @param target 目标数据
     * @return 找到的结点指针，未找到返回 nullptr
     */
    ThreadedNode<T>* find(const T& target) const;

    // ========== 工具 ==========
    /**
     * 获取树的根结点
     */
    ThreadedNode<T>* root() const { return root_; }

    /**
     * 获取树的结点个数
     */
    int size() const { return size_; }

    /**
     * 判断树是否为空
     */
    bool empty() const { return root_ == nullptr; }

    /**
     * 获取树的高度
     */
    int height() const;

    /**
     * 打印树形结构（可视化）
     */
    void print_tree() const;

    /**
     * 判断是否已进行中序线索化
     */
    bool is_in_threaded() const { return in_threaded_; }

    /**
     * 判断是否已进行前序线索化
     */
    bool is_pre_threaded() const { return pre_threaded_; }

    /**
     * 判断是否已进行后序线索化
     */
    bool is_post_threaded() const { return post_threaded_; }

private:
    ThreadedNode<T>* root_;
    int size_;

    // 线索化状态标记
    bool in_threaded_;
    bool pre_threaded_;
    bool post_threaded_;

    // ========== 内部辅助函数 ==========
    // 递归销毁结点
    void destroy(ThreadedNode<T>* node);

    // 递归计算结点个数
    int count_nodes(ThreadedNode<T>* node) const;

    // 递归计算高度
    int calc_height(ThreadedNode<T>* node) const;

    // 根据前序+中序递归构建
    ThreadedNode<T>* build_pre_in(const std::vector<T>& preorder, int& pre_idx,
                                   const std::vector<T>& inorder, int in_start, int in_end);

    // 根据广义表递归构建
    ThreadedNode<T>* build_expression(const std::string& expr, int& idx);

    // 中序线索化递归
    void in_threading(ThreadedNode<T>* p, ThreadedNode<T>*& pre);

    // 前序线索化递归
    void pre_threading(ThreadedNode<T>* p, ThreadedNode<T>*& pre);

    // 后序线索化递归
    void post_threading(ThreadedNode<T>* p, ThreadedNode<T>*& pre);

    // 递归中序遍历
    void recursive_inorder(ThreadedNode<T>* node, std::vector<T>& result) const;

    // 递归前序遍历
    void recursive_preorder(ThreadedNode<T>* node, std::vector<T>& result) const;

    // 递归后序遍历
    void recursive_postorder(ThreadedNode<T>* node, std::vector<T>& result) const;

    // 打印树（内部递归）
    void print_tree(ThreadedNode<T>* node, int depth, const std::string& prefix) const;

    // 查找结点（遍历线索）
    ThreadedNode<T>* find_node(ThreadedNode<T>* node, const T& target) const;
};

// ============================================================
// 头文件包含实现（模板类需要）
// ============================================================
#include "threaded_binary_tree.cpp"

#endif // THREADED_BINARY_TREE_H
