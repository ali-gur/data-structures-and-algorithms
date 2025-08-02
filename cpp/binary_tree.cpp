#include <iostream>
#include <queue>
#include <vector>
#include <stdexcept>
#include <cmath> // Required for std::max
#include <limits> // Required for std::numeric_limits

template<typename T>
struct TreeNode {
    T val;
    TreeNode* left;
    TreeNode* right;
    
    TreeNode(const T& value) : val(value), left(nullptr), right(nullptr) {}
};

template<typename T>
class BinaryTree {
private:
    TreeNode<T>* root_;
    size_t size_;
    
    void destroy_tree(TreeNode<T>* node) {
        if (node) {
            destroy_tree(node->left);
            destroy_tree(node->right);
            delete node;
        }
    }
    
    TreeNode<T>* copy_tree(TreeNode<T>* node) {
        if (!node) return nullptr;
        
        TreeNode<T>* new_node = new TreeNode<T>(node->val);
        new_node->left = copy_tree(node->left);
        new_node->right = copy_tree(node->right);
        return new_node;
    }
    
    void inorder_traversal(TreeNode<T>* node, std::vector<T>& result) const {
        if (node) {
            inorder_traversal(node->left, result);
            result.push_back(node->val);
            inorder_traversal(node->right, result);
        }
    }
    
    void preorder_traversal(TreeNode<T>* node, std::vector<T>& result) const {
        if (node) {
            result.push_back(node->val);
            preorder_traversal(node->left, result);
            preorder_traversal(node->right, result);
        }
    }
    
    void postorder_traversal(TreeNode<T>* node, std::vector<T>& result) const {
        if (node) {
            postorder_traversal(node->left, result);
            postorder_traversal(node->right, result);
            result.push_back(node->val);
        }
    }
    
    int height(TreeNode<T>* node) const {
        if (!node) return -1;
        return 1 + std::max(height(node->left), height(node->right));
    }
    
    size_t size(TreeNode<T>* node) const {
        if (!node) return 0;
        return 1 + size(node->left) + size(node->right);
    }
    
    TreeNode<T>* find_min(TreeNode<T>* node) const {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }
    
    TreeNode<T>* find_max(TreeNode<T>* node) const {
        while (node && node->right) {
            node = node->right;
        }
        return node;
    }
    
    TreeNode<T>* delete_node(TreeNode<T>* node, const T& value) {
        if (!node) return nullptr;
        
        if (value < node->val) {
            node->left = delete_node(node->left, value);
        } else if (value > node->val) {
            node->right = delete_node(node->right, value);
        } else {
            if (!node->left) {
                TreeNode<T>* temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                TreeNode<T>* temp = node->left;
                delete node;
                return temp;
            }
            
            TreeNode<T>* temp = find_min(node->right);
            node->val = temp->val;
            node->right = delete_node(node->right, temp->val);
        }
        return node;
    }
    
public:
    BinaryTree() : root_(nullptr), size_(0) {}
    
    ~BinaryTree() {
        destroy_tree(root_);
    }
    
    BinaryTree(const BinaryTree& other) : root_(nullptr), size_(0) {
        root_ = copy_tree(other.root_);
        size_ = other.size_;
    }
    
    BinaryTree& operator=(const BinaryTree& other) {
        if (this != &other) {
            destroy_tree(root_);
            root_ = copy_tree(other.root_);
            size_ = other.size_;
        }
        return *this;
    }
    
    void insert(const T& value) {
        if (!root_) {
            root_ = new TreeNode<T>(value);
        } else {
            std::queue<TreeNode<T>*> q;
            q.push(root_);
            
            while (!q.empty()) {
                TreeNode<T>* current = q.front();
                q.pop();
                
                if (!current->left) {
                    current->left = new TreeNode<T>(value);
                    break;
                } else if (!current->right) {
                    current->right = new TreeNode<T>(value);
                    break;
                } else {
                    q.push(current->left);
                    q.push(current->right);
                }
            }
        }
        ++size_;
    }
    
    void insert_bst(const T& value) {
        if (!root_) {
            root_ = new TreeNode<T>(value);
        } else {
            TreeNode<T>* current = root_;
            while (true) {
                if (value < current->val) {
                    if (!current->left) {
                        current->left = new TreeNode<T>(value);
                        break;
                    }
                    current = current->left;
                } else {
                    if (!current->right) {
                        current->right = new TreeNode<T>(value);
                        break;
                    }
                    current = current->right;
                }
            }
        }
        ++size_;
    }
    
    TreeNode<T>* search(const T& value) const {
        TreeNode<T>* current = root_;
        while (current) {
            if (value == current->val) {
                return current;
            } else if (value < current->val) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
        return nullptr;
    }
    
    std::vector<T> inorder_traversal() const {
        std::vector<T> result;
        inorder_traversal(root_, result);
        return result;
    }
    
    std::vector<T> preorder_traversal() const {
        std::vector<T> result;
        preorder_traversal(root_, result);
        return result;
    }
    
    std::vector<T> postorder_traversal() const {
        std::vector<T> result;
        postorder_traversal(root_, result);
        return result;
    }
    
    std::vector<std::vector<T>> level_order_traversal() const {
        std::vector<std::vector<T>> result;
        if (!root_) return result;
        
        std::queue<TreeNode<T>*> q;
        q.push(root_);
        
        while (!q.empty()) {
            size_t level_size = q.size();
            std::vector<T> level;
            
            for (size_t i = 0; i < level_size; ++i) {
                TreeNode<T>* current = q.front();
                q.pop();
                level.push_back(current->val);
                
                if (current->left) {
                    q.push(current->left);
                }
                if (current->right) {
                    q.push(current->right);
                }
            }
            result.push_back(level);
        }
        return result;
    }
    
    int height() const {
        return height(root_);
    }
    
    size_t size() const {
        return size_;
    }
    
    bool empty() const {
        return root_ == nullptr;
    }
    
    bool is_bst() const {
        return is_bst_helper(root_, std::numeric_limits<T>::min(), std::numeric_limits<T>::max());
    }
    
    bool is_bst_helper(TreeNode<T>* node, T min_val, T max_val) const {
        if (!node) return true;
        
        if (node->val <= min_val || node->val >= max_val) {
            return false;
        }
        
        return is_bst_helper(node->left, min_val, node->val) &&
               is_bst_helper(node->right, node->val, max_val);
    }
    
    void delete_node(const T& value) {
        root_ = delete_node(root_, value);
        --size_;
    }
    
    T& min() {
        if (!root_) {
            throw std::runtime_error("Tree is empty");
        }
        return find_min(root_)->val;
    }
    
    const T& min() const {
        if (!root_) {
            throw std::runtime_error("Tree is empty");
        }
        return find_min(root_)->val;
    }
    
    T& max() {
        if (!root_) {
            throw std::runtime_error("Tree is empty");
        }
        return find_max(root_)->val;
    }
    
    const T& max() const {
        if (!root_) {
            throw std::runtime_error("Tree is empty");
        }
        return find_max(root_)->val;
    }
    
    void clear() {
        destroy_tree(root_);
        root_ = nullptr;
        size_ = 0;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const BinaryTree& tree) {
        if (tree.empty()) {
            os << "Empty Tree";
            return os;
        }
        
        std::vector<std::vector<T>> levels = tree.level_order_traversal();
        for (size_t i = 0; i < levels.size(); ++i) {
            os << "Level " << i << ": ";
            for (size_t j = 0; j < levels[i].size(); ++j) {
                if (j > 0) os << ", ";
                os << levels[i][j];
            }
            os << std::endl;
        }
        return os;
    }
}; 