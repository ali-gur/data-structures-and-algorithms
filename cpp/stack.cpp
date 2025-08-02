#include <iostream>
#include <stdexcept>
#include <vector>

template<typename T>
class ArrayStack {
private:
    T* data;
    size_t capacity_;
    size_t top_;
    
    void resize(size_t new_capacity) {
        T* new_data = new T[new_capacity];
        for (size_t i = 0; i <= top_; ++i) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        capacity_ = new_capacity;
    }
    
public:
    ArrayStack(size_t initial_capacity = 10) 
        : capacity_(initial_capacity), top_(-1) {
        data = new T[capacity_];
    }
    
    ~ArrayStack() {
        delete[] data;
    }
    
    ArrayStack(const ArrayStack& other) 
        : capacity_(other.capacity_), top_(other.top_) {
        data = new T[capacity_];
        for (size_t i = 0; i <= top_; ++i) {
            data[i] = other.data[i];
        }
    }
    
    ArrayStack& operator=(const ArrayStack& other) {
        if (this != &other) {
            delete[] data;
            capacity_ = other.capacity_;
            top_ = other.top_;
            data = new T[capacity_];
            for (size_t i = 0; i <= top_; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }
    
    void push(const T& value) {
        if (top_ >= capacity_ - 1) {
            resize(2 * capacity_);
        }
        data[++top_] = value;
    }
    
    T pop() {
        if (is_empty()) {
            throw std::runtime_error("Stack is empty");
        }
        return data[top_--];
    }
    
    T& top() {
        if (is_empty()) {
            throw std::runtime_error("Stack is empty");
        }
        return data[top_];
    }
    
    const T& top() const {
        if (is_empty()) {
            throw std::runtime_error("Stack is empty");
        }
        return data[top_];
    }
    
    bool is_empty() const {
        return top_ == -1;
    }
    
    bool is_full() const {
        return top_ == capacity_ - 1;
    }
    
    size_t size() const {
        return top_ + 1;
    }
    
    void clear() {
        top_ = -1;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const ArrayStack& stack) {
        os << "[";
        for (int i = stack.top_; i >= 0; --i) {
            if (i != stack.top_) os << ", ";
            os << stack.data[i];
        }
        os << "]";
        return os;
    }
};

template<typename T>
class LinkedListStack {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };
    
    Node* head_;
    size_t size_;
    
public:
    LinkedListStack() : head_(nullptr), size_(0) {}
    
    ~LinkedListStack() {
        clear();
    }
    
    LinkedListStack(const LinkedListStack& other) : head_(nullptr), size_(0) {
        if (other.head_) {
            Node* current = other.head_;
            std::vector<T> temp;
            while (current) {
                temp.push_back(current->data);
                current = current->next;
            }
            for (auto it = temp.rbegin(); it != temp.rend(); ++it) {
                push(*it);
            }
        }
    }
    
    LinkedListStack& operator=(const LinkedListStack& other) {
        if (this != &other) {
            clear();
            LinkedListStack temp(other);
            std::swap(head_, temp.head_);
            std::swap(size_, temp.size_);
        }
        return *this;
    }
    
    void push(const T& value) {
        Node* new_node = new Node(value);
        new_node->next = head_;
        head_ = new_node;
        ++size_;
    }
    
    T pop() {
        if (is_empty()) {
            throw std::runtime_error("Stack is empty");
        }
        
        Node* temp = head_;
        T value = temp->data;
        head_ = head_->next;
        delete temp;
        --size_;
        return value;
    }
    
    T& top() {
        if (is_empty()) {
            throw std::runtime_error("Stack is empty");
        }
        return head_->data;
    }
    
    const T& top() const {
        if (is_empty()) {
            throw std::runtime_error("Stack is empty");
        }
        return head_->data;
    }
    
    bool is_empty() const {
        return head_ == nullptr;
    }
    
    size_t size() const {
        return size_;
    }
    
    void clear() {
        while (head_) {
            Node* temp = head_;
            head_ = head_->next;
            delete temp;
        }
        size_ = 0;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const LinkedListStack& stack) {
        os << "[";
        Node* current = stack.head_;
        while (current) {
            os << current->data;
            if (current->next) os << " -> ";
            current = current->next;
        }
        os << "]";
        return os;
    }
};

template<typename T>
class MinStack {
private:
    struct Node {
        T data;
        T min_so_far;
        Node* next;
        Node(const T& value, const T& min_val) 
            : data(value), min_so_far(min_val), next(nullptr) {}
    };
    
    Node* head_;
    size_t size_;
    
public:
    MinStack() : head_(nullptr), size_(0) {}
    
    ~MinStack() {
        clear();
    }
    
    void push(const T& value) {
        T min_val = value;
        if (head_ && head_->min_so_far < value) {
            min_val = head_->min_so_far;
        }
        
        Node* new_node = new Node(value, min_val);
        new_node->next = head_;
        head_ = new_node;
        ++size_;
    }
    
    T pop() {
        if (is_empty()) {
            throw std::runtime_error("Stack is empty");
        }
        
        Node* temp = head_;
        T value = temp->data;
        head_ = head_->next;
        delete temp;
        --size_;
        return value;
    }
    
    T& top() {
        if (is_empty()) {
            throw std::runtime_error("Stack is empty");
        }
        return head_->data;
    }
    
    const T& top() const {
        if (is_empty()) {
            throw std::runtime_error("Stack is empty");
        }
        return head_->data;
    }
    
    T& get_min() {
        if (is_empty()) {
            throw std::runtime_error("Stack is empty");
        }
        return head_->min_so_far;
    }
    
    const T& get_min() const {
        if (is_empty()) {
            throw std::runtime_error("Stack is empty");
        }
        return head_->min_so_far;
    }
    
    bool is_empty() const {
        return head_ == nullptr;
    }
    
    size_t size() const {
        return size_;
    }
    
    void clear() {
        while (head_) {
            Node* temp = head_;
            head_ = head_->next;
            delete temp;
        }
        size_ = 0;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const MinStack& stack) {
        os << "[";
        Node* current = stack.head_;
        while (current) {
            os << current->data;
            if (current->next) os << " -> ";
            current = current->next;
        }
        os << "]";
        return os;
    }
};

template<typename T>
class TwoStack {
private:
    T* data;
    size_t capacity_;
    size_t top1_;
    size_t top2_;
    
public:
    TwoStack(size_t capacity) 
        : capacity_(capacity), top1_(-1), top2_(capacity) {
        data = new T[capacity_];
    }
    
    ~TwoStack() {
        delete[] data;
    }
    
    void push1(const T& value) {
        if (top1_ + 1 >= top2_) {
            throw std::runtime_error("Stack 1 is full");
        }
        data[++top1_] = value;
    }
    
    void push2(const T& value) {
        if (top2_ - 1 <= top1_) {
            throw std::runtime_error("Stack 2 is full");
        }
        data[--top2_] = value;
    }
    
    T pop1() {
        if (is_empty1()) {
            throw std::runtime_error("Stack 1 is empty");
        }
        return data[top1_--];
    }
    
    T pop2() {
        if (is_empty2()) {
            throw std::runtime_error("Stack 2 is empty");
        }
        return data[top2_++];
    }
    
    T& top1() {
        if (is_empty1()) {
            throw std::runtime_error("Stack 1 is empty");
        }
        return data[top1_];
    }
    
    T& top2() {
        if (is_empty2()) {
            throw std::runtime_error("Stack 2 is empty");
        }
        return data[top2_];
    }
    
    bool is_empty1() const {
        return top1_ == -1;
    }
    
    bool is_empty2() const {
        return top2_ == capacity_;
    }
    
    size_t size1() const {
        return top1_ + 1;
    }
    
    size_t size2() const {
        return capacity_ - top2_;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const TwoStack& stack) {
        os << "Stack 1: [";
        for (int i = stack.top1_; i >= 0; --i) {
            if (i != stack.top1_) os << ", ";
            os << stack.data[i];
        }
        os << "], Stack 2: [";
        for (size_t i = stack.top2_; i < stack.capacity_; ++i) {
            if (i != stack.top2_) os << ", ";
            os << stack.data[i];
        }
        os << "]";
        return os;
    }
}; 