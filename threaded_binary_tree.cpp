// ============================================================
// 线索二叉树实现 (Implementation of Threaded Binary Tree)
// ============================================================

#include <algorithm>
#include <stack>
#include <queue>
#include <sstream>
#include <iomanip>

// ============================================================
// 构造函数与析构函数
// ============================================================

template <typename T>
ThreadedBinaryTree<T>::ThreadedBinaryTree()
    : root_(nullptr)
    , size_(0)
    , in_threaded_(false)
    , pre_threaded_(false)
    , post_threaded_(false)
{}

template <typename T>
ThreadedBinaryTree<T>::~ThreadedBinaryTree() {
    destroy(root_);
}

template <typename T>
void ThreadedBinaryTree<T>::destroy(ThreadedNode<T>* node) {
    if (node == nullptr) return;

    // 注意：线索化后 ltag/rtag 为 true 的指针指向的是线索，不是孩子
    // 所以需要根据 tag 判断是否递归销毁孩子结点
    // 为了安全，在销毁前先"解除"线索化——其实直接按普通树来销毁即可
    // 因为我们不能只靠 tag 判断，线索可能指向非子树结点

    // 策略：收集所有结点然后安全删除
    // 使用层序遍历收集
    std::queue<ThreadedNode<T>*> q;
    if (root_ != nullptr) {
        q.push(root_);
    }

    // 用一个集合记录已访问过的结点，避免线索导致的循环
    std::vector<ThreadedNode<T>*> nodes;

    // 先用常规方式遍历树结构
    // 这里使用非线索化的遍历：对每个结点，如果 ltag=false 则左孩子入队，
    // 如果 rtag=false 则右孩子入队
    while (!q.empty()) {
        ThreadedNode<T>* cur = q.front();
        q.pop();
        nodes.push_back(cur);

        if (!cur->ltag && cur->left != nullptr) {
            q.push(cur->left);
        }
        if (!cur->rtag && cur->right != nullptr) {
            q.push(cur->right);
        }
    }

    // 安全删除所有结点
    for (auto* n : nodes) {
        delete n;
    }
}

// ============================================================
// 构建方法
// ============================================================

template <typename T>
bool ThreadedBinaryTree<T>::build_from_pre_in(
    const std::vector<T>& preorder,
    const std::vector<T>& inorder)
{
    if (preorder.empty() || preorder.size() != inorder.size()) {
        return false;
    }

    // 清除旧树
    destroy(root_);
    root_ = nullptr;
    size_ = 0;
    in_threaded_ = false;
    pre_threaded_ = false;
    post_threaded_ = false;

    int pre_idx = 0;
    root_ = build_pre_in(preorder, pre_idx, inorder, 0, (int)inorder.size() - 1);
    size_ = count_nodes(root_);
    return root_ != nullptr;
}

template <typename T>
ThreadedNode<T>* ThreadedBinaryTree<T>::build_pre_in(
    const std::vector<T>& preorder, int& pre_idx,
    const std::vector<T>& inorder, int in_start, int in_end)
{
    if (in_start > in_end || pre_idx >= (int)preorder.size()) {
        return nullptr;
    }

    T root_val = preorder[pre_idx++];
    auto* node = new ThreadedNode<T>(root_val);

    // 在中序序列中找到根的位置
    int in_root = -1;
    for (int i = in_start; i <= in_end; ++i) {
        if (inorder[i] == root_val) {
            in_root = i;
            break;
        }
    }

    if (in_root == -1) {
        delete node;
        return nullptr; // 序列不合法
    }

    // 递归构建左右子树
    node->left  = build_pre_in(preorder, pre_idx, inorder, in_start, in_root - 1);
    node->right = build_pre_in(preorder, pre_idx, inorder, in_root + 1, in_end);

    return node;
}

template <typename T>
bool ThreadedBinaryTree<T>::build_from_expression(const std::string& expression) {
    destroy(root_);
    root_ = nullptr;
    size_ = 0;
    in_threaded_ = false;
    pre_threaded_ = false;
    post_threaded_ = false;

    int idx = 0;
    root_ = build_expression(expression, idx);
    size_ = count_nodes(root_);
    return root_ != nullptr;
}

template <typename T>
ThreadedNode<T>* ThreadedBinaryTree<T>::build_expression(
    const std::string& expr, int& idx)
{
    if (idx >= (int)expr.size()) return nullptr;

    // 跳过逗号和空格
    while (idx < (int)expr.size() &&
           (expr[idx] == ',' || expr[idx] == ' ')) {
        ++idx;
    }

    if (idx >= (int)expr.size() || expr[idx] == ')') {
        return nullptr;
    }

    // 读取结点数据（假设是单个字符，如 A, B, C...）
    // 对于通用类型，这里简化处理
    T val;
    if constexpr (std::is_same_v<T, char>) {
        val = expr[idx++];
    } else {
        // 通用类型不做解析，仅用于 char 特化
        return nullptr;
    }

    auto* node = new ThreadedNode<T>(val);

    // 检查是否有子树 (左括号)
    if (idx < (int)expr.size() && expr[idx] == '(') {
        ++idx; // 跳过 '('
        node->left = build_expression(expr, idx);

        if (idx < (int)expr.size() && expr[idx] == ',') {
            ++idx; // 跳过 ','
            node->right = build_expression(expr, idx);
        }

        if (idx < (int)expr.size() && expr[idx] == ')') {
            ++idx; // 跳过 ')'
        }
    }

    return node;
}

template <typename T>
void ThreadedBinaryTree<T>::build_from_level_order(
    const std::vector<T>& seq, const T& null_marker)
{
    destroy(root_);
    root_ = nullptr;
    size_ = 0;
    in_threaded_ = false;
    pre_threaded_ = false;
    post_threaded_ = false;

    if (seq.empty() || seq[0] == null_marker) return;

    std::queue<ThreadedNode<T>*> q;
    root_ = new ThreadedNode<T>(seq[0]);
    q.push(root_);

    int i = 1;
    while (!q.empty() && i < (int)seq.size()) {
        ThreadedNode<T>* cur = q.front();
        q.pop();

        // 左孩子
        if (i < (int)seq.size() && seq[i] != null_marker) {
            cur->left = new ThreadedNode<T>(seq[i]);
            q.push(cur->left);
        }
        ++i;

        // 右孩子
        if (i < (int)seq.size() && seq[i] != null_marker) {
            cur->right = new ThreadedNode<T>(seq[i]);
            q.push(cur->right);
        }
        ++i;
    }

    size_ = count_nodes(root_);
}

// ============================================================
// 线索化
// ============================================================

template <typename T>
void ThreadedBinaryTree<T>::in_thread() {
    if (root_ == nullptr) return;

    ThreadedNode<T>* pre = nullptr;
    in_threading(root_, pre);

    // 最后一个结点的右线索
    // pre 现在指向中序遍历的最后一个结点
    // 它的右孩子一定是空的（或之前已经是线索），设置为线索
    // pre在递归结束后已经是最右结点，它的right已经是nullptr

    in_threaded_ = true;
}

template <typename T>
void ThreadedBinaryTree<T>::in_threading(ThreadedNode<T>* p, ThreadedNode<T>*& pre) {
    if (p == nullptr) return;

    // 递归线索化左子树
    in_threading(p->left, pre);

    // 处理当前结点
    // 如果左孩子为空，则建立前驱线索
    if (p->left == nullptr) {
        p->ltag = true;
        p->left = pre;
    }

    // 如果前驱的右孩子为空，则建立后继线索（指向当前结点）
    if (pre != nullptr && pre->right == nullptr) {
        pre->rtag = true;
        pre->right = p;
    }

    // 更新前驱
    pre = p;

    // 递归线索化右子树
    in_threading(p->right, pre);
}

template <typename T>
void ThreadedBinaryTree<T>::pre_thread() {
    if (root_ == nullptr) return;

    ThreadedNode<T>* pre = nullptr;
    pre_threading(root_, pre);

    pre_threaded_ = true;
}

template <typename T>
void ThreadedBinaryTree<T>::pre_threading(ThreadedNode<T>* p, ThreadedNode<T>*& pre) {
    if (p == nullptr) return;

    // 处理当前结点
    if (p->left == nullptr) {
        p->ltag = true;
        p->left = pre;
    }

    if (pre != nullptr && pre->right == nullptr) {
        pre->rtag = true;
        pre->right = p;
    }

    pre = p;

    // 注意：只有 ltag 为 false 时才递归左子树（避免在线索上死循环）
    if (!p->ltag) {
        pre_threading(p->left, pre);
    }
    if (!p->rtag) {
        pre_threading(p->right, pre);
    }
}

template <typename T>
void ThreadedBinaryTree<T>::post_thread() {
    if (root_ == nullptr) return;

    ThreadedNode<T>* pre = nullptr;
    post_threading(root_, pre);

    post_threaded_ = true;
}

template <typename T>
void ThreadedBinaryTree<T>::post_threading(ThreadedNode<T>* p, ThreadedNode<T>*& pre) {
    if (p == nullptr) return;

    // 递归线索化左子树
    post_threading(p->left, pre);

    // 递归线索化右子树
    post_threading(p->right, pre);

    // 处理当前结点
    if (p->left == nullptr) {
        p->ltag = true;
        p->left = pre;
    }

    if (pre != nullptr && pre->right == nullptr) {
        pre->rtag = true;
        pre->right = p;
    }

    pre = p;
}

// ============================================================
// 基于线索的遍历
// ============================================================

template <typename T>
std::vector<T> ThreadedBinaryTree<T>::inorder_traversal() const {
    std::vector<T> result;
    if (root_ == nullptr) return result;

    // 找到中序遍历的第一个结点（最左下的结点）
    ThreadedNode<T>* cur = root_;
    while (!cur->ltag && cur->left != nullptr) {
        cur = cur->left;
    }

    // 沿后继线索遍历
    while (cur != nullptr) {
        result.push_back(cur->data);

        // 如果右指针是线索，直接跳到后继
        if (cur->rtag) {
            cur = cur->right;
        } else {
            // 否则进入右子树，然后找到最左下的结点
            cur = cur->right;
            while (cur != nullptr && !cur->ltag && cur->left != nullptr) {
                cur = cur->left;
            }
        }
    }

    return result;
}

template <typename T>
std::vector<T> ThreadedBinaryTree<T>::preorder_traversal() const {
    std::vector<T> result;
    if (root_ == nullptr) return result;

    ThreadedNode<T>* cur = root_;

    while (cur != nullptr) {
        result.push_back(cur->data);

        if (!cur->ltag && cur->left != nullptr) {
            // 有左孩子，进入左子树
            cur = cur->left;
        } else if (!cur->rtag && cur->right != nullptr) {
            // 没有左孩子但有右孩子，进入右子树
            cur = cur->right;
        } else {
            // 叶子结点或只有线索，沿后继线索走
            while (cur != nullptr && cur->rtag) {
                cur = cur->right;
            }
            if (cur != nullptr) {
                cur = cur->right; // 进入真正的右子树（如果有的话）
            }
        }
    }

    return result;
}

// ============================================================
// 递归遍历（常规方法，用于验证）
// ============================================================

template <typename T>
std::vector<T> ThreadedBinaryTree<T>::recursive_inorder() const {
    std::vector<T> result;
    recursive_inorder(root_, result);
    return result;
}

template <typename T>
void ThreadedBinaryTree<T>::recursive_inorder(ThreadedNode<T>* node,
                                               std::vector<T>& result) const {
    if (node == nullptr) return;
    if (!node->ltag) recursive_inorder(node->left, result);
    result.push_back(node->data);
    if (!node->rtag) recursive_inorder(node->right, result);
}

template <typename T>
std::vector<T> ThreadedBinaryTree<T>::recursive_preorder() const {
    std::vector<T> result;
    recursive_preorder(root_, result);
    return result;
}

template <typename T>
void ThreadedBinaryTree<T>::recursive_preorder(ThreadedNode<T>* node,
                                                std::vector<T>& result) const {
    if (node == nullptr) return;
    result.push_back(node->data);
    if (!node->ltag) recursive_preorder(node->left, result);
    if (!node->rtag) recursive_preorder(node->right, result);
}

template <typename T>
std::vector<T> ThreadedBinaryTree<T>::recursive_postorder() const {
    std::vector<T> result;
    recursive_postorder(root_, result);
    return result;
}

template <typename T>
void ThreadedBinaryTree<T>::recursive_postorder(ThreadedNode<T>* node,
                                                 std::vector<T>& result) const {
    if (node == nullptr) return;
    if (!node->ltag) recursive_postorder(node->left, result);
    if (!node->rtag) recursive_postorder(node->right, result);
    result.push_back(node->data);
}

// ============================================================
// 查找前驱和后继
// ============================================================

template <typename T>
ThreadedNode<T>* ThreadedBinaryTree<T>::inorder_predecessor(
    ThreadedNode<T>* p) const
{
    if (p == nullptr) return nullptr;

    // 如果左指针是线索，直接返回前驱
    if (p->ltag) {
        return p->left;
    }

    // 否则，前驱是左子树的最右下的结点
    ThreadedNode<T>* cur = p->left;
    while (cur != nullptr && !cur->rtag && cur->right != nullptr) {
        cur = cur->right;
    }
    return cur;
}

template <typename T>
ThreadedNode<T>* ThreadedBinaryTree<T>::inorder_successor(
    ThreadedNode<T>* p) const
{
    if (p == nullptr) return nullptr;

    // 如果右指针是线索，直接返回后继
    if (p->rtag) {
        return p->right;
    }

    // 否则，后继是右子树的最左下的结点
    ThreadedNode<T>* cur = p->right;
    while (cur != nullptr && !cur->ltag && cur->left != nullptr) {
        cur = cur->left;
    }
    return cur;
}

template <typename T>
ThreadedNode<T>* ThreadedBinaryTree<T>::preorder_successor(
    ThreadedNode<T>* p) const
{
    if (p == nullptr) return nullptr;

    // 如果有左孩子，后继就是左孩子
    if (!p->ltag && p->left != nullptr) {
        return p->left;
    }

    // 否则，如果有右孩子，后继就是右孩子
    if (!p->rtag && p->right != nullptr) {
        return p->right;
    }

    // 叶子结点，沿后继线索走
    return p->right;
}

// ============================================================
// 修改
// ============================================================

template <typename T>
bool ThreadedBinaryTree<T>::insert_inorder(const T& parent_data,
                                            const T& child_data, bool as_left)
{
    ThreadedNode<T>* parent = find(parent_data);
    if (parent == nullptr) return false;

    auto* child = new ThreadedNode<T>(child_data);

    if (as_left) {
        if (parent->ltag) {
            // 左指针是线索：新结点插入为左孩子
            // 新结点的前驱 = parent 原来的前驱
            child->ltag = true;
            child->left = parent->left;

            // 新结点的后继 = parent
            child->rtag = true;
            child->right = parent;

            // 更新 parent
            parent->ltag = false;
            parent->left = child;
        } else {
            return false; // 已有左孩子，不能插入
        }
    } else {
        if (parent->rtag) {
            // 右指针是线索：新结点插入为右孩子
            // 新结点的前驱 = parent
            child->ltag = true;
            child->left = parent;

            // 新结点的后继 = parent 原来的后继
            child->rtag = true;
            child->right = parent->right;

            // 更新 parent
            parent->rtag = false;
            parent->right = child;

            // 如果原后继存在，更新其后继的前驱线索
            // （这里简化处理，实际需要更新）
        } else {
            return false; // 已有右孩子，不能插入
        }
    }

    ++size_;
    return true;
}

template <typename T>
ThreadedNode<T>* ThreadedBinaryTree<T>::find(const T& target) const {
    return find_node(root_, target);
}

template <typename T>
ThreadedNode<T>* ThreadedBinaryTree<T>::find_node(ThreadedNode<T>* node,
                                                    const T& target) const {
    if (node == nullptr) return nullptr;
    if (node->data == target) return node;

    ThreadedNode<T>* result = nullptr;

    // 在左子树中查找（如果不是线索）
    if (!node->ltag) {
        result = find_node(node->left, target);
        if (result != nullptr) return result;
    }

    // 在右子树中查找（如果不是线索）
    if (!node->rtag) {
        result = find_node(node->right, target);
    }

    return result;
}

// ============================================================
// 工具方法
// ============================================================

template <typename T>
int ThreadedBinaryTree<T>::count_nodes(ThreadedNode<T>* node) const {
    if (node == nullptr) return 0;
    int count = 1;
    if (!node->ltag) count += count_nodes(node->left);
    if (!node->rtag) count += count_nodes(node->right);
    return count;
}

template <typename T>
int ThreadedBinaryTree<T>::height() const {
    return calc_height(root_);
}

template <typename T>
int ThreadedBinaryTree<T>::calc_height(ThreadedNode<T>* node) const {
    if (node == nullptr) return 0;
    int lh = 0, rh = 0;
    if (!node->ltag) lh = calc_height(node->left);
    if (!node->rtag) rh = calc_height(node->right);
    return 1 + std::max(lh, rh);
}

template <typename T>
void ThreadedBinaryTree<T>::print_tree() const {
    if (root_ == nullptr) {
        std::cout << "(空树)" << std::endl;
        return;
    }
    std::cout << "\n树形结构（向左旋转90度）:\n";
    std::cout << "══════════════════════════════════════\n";
    print_tree(root_, 0, "");
    std::cout << "══════════════════════════════════════\n\n";
}

template <typename T>
void ThreadedBinaryTree<T>::print_tree(ThreadedNode<T>* node, int depth,
                                        const std::string& prefix) const {
    if (node == nullptr) return;

    // 先打印右子树
    if (!node->rtag) {
        print_tree(node->right, depth + 1, prefix);
    }

    // 打印当前结点
    std::cout << std::setw(depth * 6) << "";

    // 标记线索
    std::string left_type  = node->ltag ? "L" : "l";
    std::string right_type = node->rtag ? "R" : "r";

    if (node->ltag && node->rtag) {
        std::cout << "[" << node->data << "] ←两个都是线索\n";
    } else if (node->ltag) {
        std::cout << "[" << node->data << "] ←左线索\n";
    } else if (node->rtag) {
        std::cout << "[" << node->data << "] ←右线索\n";
    } else {
        std::cout << node->data << "\n";
    }

    // 再打印左子树
    if (!node->ltag) {
        print_tree(node->left, depth + 1, prefix);
    }
}
