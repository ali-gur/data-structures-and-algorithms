#include <iostream>
#include <stdexcept>

template<typename T>
struct Node {
    T data;
    Node* next;
    
    Node(const T& value) : data(value), next(nullptr) {}
};

template<typename T>
struct DoublyNode {
    T data;
    DoublyNode* next;
    DoublyNode* prev;
    
    DoublyNode(const T& value) : data(value), next(nullptr), prev(nullptr) {}
};

template<typename T>
class SinglyLinkedList {
private:
    Node<T>* head_;
    size_t size_;
    
public:
    SinglyLinkedList() : head_(nullptr), size_(0) {}
    
    ~SinglyLinkedList() {
        clear();
    }
    
    SinglyLinkedList(const SinglyLinkedList& other) : head_(nullptr), size_(0) {
        Node<T>* current = other.head_;
        while (current) {
            push_back(current->data);
            current = current->next;
        }
    }
    
    SinglyLinkedList& operator=(const SinglyLinkedList& other) {
        if (this != &other) {
            clear();
            Node<T>* current = other.head_;
            while (current) {
                push_back(current->data);
                current = current->next;
            }
        }
        return *this;
    }
    
    void push_back(const T& value) {
        Node<T>* new_node = new Node<T>(value);
        
        if (!head_) {
            head_ = new_node;
        } else {
            Node<T>* current = head_;
            while (current->next) {
                current = current->next;
            }
            current->next = new_node;
        }
        ++size_;
    }
    
    void push_front(const T& value) {
        Node<T>* new_node = new Node<T>(value);
        new_node->next = head_;
        head_ = new_node;
        ++size_;
    }
    
    void insert_after(Node<T>* prev_node, const T& value) {
        if (!prev_node) return;
        
        Node<T>* new_node = new Node<T>(value);
        new_node->next = prev_node->next;
        prev_node->next = new_node;
        ++size_;
    }
    
    void remove(const T& value) {
        if (!head_) return;
        
        if (head_->data == value) {
            Node<T>* temp = head_;
            head_ = head_->next;
            delete temp;
            --size_;
            return;
        }
        
        Node<T>* current = head_;
        while (current->next) {
            if (current->next->data == value) {
                Node<T>* temp = current->next;
                current->next = current->next->next;
                delete temp;
                --size_;
                return;
            }
            current = current->next;
        }
    }
    
    Node<T>* search(const T& value) {
        Node<T>* current = head_;
        while (current) {
            if (current->data == value) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }
    
    void reverse() {
        Node<T>* prev = nullptr;
        Node<T>* current = head_;
        Node<T>* next = nullptr;
        
        while (current) {
            next = current->next;
            current->next = prev;
            prev = current;
            current = next;
        }
        head_ = prev;
    }
    
    T& front() {
        if (!head_) {
            throw std::runtime_error("List is empty");
        }
        return head_->data;
    }
    
    const T& front() const {
        if (!head_) {
            throw std::runtime_error("List is empty");
        }
        return head_->data;
    }
    
    T& back() {
        if (!head_) {
            throw std::runtime_error("List is empty");
        }
        Node<T>* current = head_;
        while (current->next) {
            current = current->next;
        }
        return current->data;
    }
    
    const T& back() const {
        if (!head_) {
            throw std::runtime_error("List is empty");
        }
        Node<T>* current = head_;
        while (current->next) {
            current = current->next;
        }
        return current->data;
    }
    
    void pop_front() {
        if (!head_) {
            throw std::runtime_error("List is empty");
        }
        Node<T>* temp = head_;
        head_ = head_->next;
        delete temp;
        --size_;
    }
    
    void pop_back() {
        if (!head_) {
            throw std::runtime_error("List is empty");
        }
        
        if (!head_->next) {
            delete head_;
            head_ = nullptr;
        } else {
            Node<T>* current = head_;
            while (current->next->next) {
                current = current->next;
            }
            delete current->next;
            current->next = nullptr;
        }
        --size_;
    }
    
    size_t size() const {
        return size_;
    }
    
    bool empty() const {
        return size_ == 0;
    }
    
    void clear() {
        while (head_) {
            Node<T>* temp = head_;
            head_ = head_->next;
            delete temp;
        }
        size_ = 0;
    }
    
    Node<T>* begin() {
        return head_;
    }
    
    const Node<T>* begin() const {
        return head_;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const SinglyLinkedList& list) {
        Node<T>* current = list.head_;
        while (current) {
            os << current->data;
            if (current->next) os << " -> ";
            current = current->next;
        }
        return os;
    }
};

template<typename T>
class DoublyLinkedList {
private:
    DoublyNode<T>* head_;
    DoublyNode<T>* tail_;
    size_t size_;
    
public:
    DoublyLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}
    
    ~DoublyLinkedList() {
        clear();
    }
    
    DoublyLinkedList(const DoublyLinkedList& other) : head_(nullptr), tail_(nullptr), size_(0) {
        DoublyNode<T>* current = other.head_;
        while (current) {
            push_back(current->data);
            current = current->next;
        }
    }
    
    DoublyLinkedList& operator=(const DoublyLinkedList& other) {
        if (this != &other) {
            clear();
            DoublyNode<T>* current = other.head_;
            while (current) {
                push_back(current->data);
                current = current->next;
            }
        }
        return *this;
    }
    
    void push_back(const T& value) {
        DoublyNode<T>* new_node = new DoublyNode<T>(value);
        
        if (!head_) {
            head_ = tail_ = new_node;
        } else {
            new_node->prev = tail_;
            tail_->next = new_node;
            tail_ = new_node;
        }
        ++size_;
    }
    
    void push_front(const T& value) {
        DoublyNode<T>* new_node = new DoublyNode<T>(value);
        
        if (!head_) {
            head_ = tail_ = new_node;
        } else {
            new_node->next = head_;
            head_->prev = new_node;
            head_ = new_node;
        }
        ++size_;
    }
    
    void remove(const T& value) {
        DoublyNode<T>* current = head_;
        
        while (current) {
            if (current->data == value) {
                if (current->prev) {
                    current->prev->next = current->next;
                } else {
                    head_ = current->next;
                }
                
                if (current->next) {
                    current->next->prev = current->prev;
                } else {
                    tail_ = current->prev;
                }
                
                delete current;
                --size_;
                return;
            }
            current = current->next;
        }
    }
    
    DoublyNode<T>* search(const T& value) {
        DoublyNode<T>* current = head_;
        while (current) {
            if (current->data == value) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }
    
    T& front() {
        if (!head_) {
            throw std::runtime_error("List is empty");
        }
        return head_->data;
    }
    
    const T& front() const {
        if (!head_) {
            throw std::runtime_error("List is empty");
        }
        return head_->data;
    }
    
    T& back() {
        if (!tail_) {
            throw std::runtime_error("List is empty");
        }
        return tail_->data;
    }
    
    const T& back() const {
        if (!tail_) {
            throw std::runtime_error("List is empty");
        }
        return tail_->data;
    }
    
    void pop_front() {
        if (!head_) {
            throw std::runtime_error("List is empty");
        }
        
        DoublyNode<T>* temp = head_;
        head_ = head_->next;
        
        if (head_) {
            head_->prev = nullptr;
        } else {
            tail_ = nullptr;
        }
        
        delete temp;
        --size_;
    }
    
    void pop_back() {
        if (!tail_) {
            throw std::runtime_error("List is empty");
        }
        
        DoublyNode<T>* temp = tail_;
        tail_ = tail_->prev;
        
        if (tail_) {
            tail_->next = nullptr;
        } else {
            head_ = nullptr;
        }
        
        delete temp;
        --size_;
    }
    
    size_t size() const {
        return size_;
    }
    
    bool empty() const {
        return size_ == 0;
    }
    
    void clear() {
        while (head_) {
            DoublyNode<T>* temp = head_;
            head_ = head_->next;
            delete temp;
        }
        head_ = tail_ = nullptr;
        size_ = 0;
    }
    
    DoublyNode<T>* begin() {
        return head_;
    }
    
    const DoublyNode<T>* begin() const {
        return head_;
    }
    
    DoublyNode<T>* end() {
        return tail_;
    }
    
    const DoublyNode<T>* end() const {
        return tail_;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const DoublyLinkedList& list) {
        DoublyNode<T>* current = list.head_;
        while (current) {
            os << current->data;
            if (current->next) os << " <-> ";
            current = current->next;
        }
        return os;
    }
}; 