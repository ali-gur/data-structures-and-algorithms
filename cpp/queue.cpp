#include <iostream>
#include <stdexcept>
#include <queue>
#include <vector>

template<typename T>
class ArrayQueue {
private:
    T* data;
    size_t capacity_;
    size_t front_;
    size_t rear_;
    size_t size_;
    
    void resize(size_t new_capacity) {
        T* new_data = new T[new_capacity];
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = data[(front_ + i) % capacity_];
        }
        delete[] data;
        data = new_data;
        front_ = 0;
        rear_ = size_;
        capacity_ = new_capacity;
    }
    
public:
    ArrayQueue(size_t initial_capacity = 10) 
        : capacity_(initial_capacity), front_(0), rear_(0), size_(0) {
        data = new T[capacity_];
    }
    
    ~ArrayQueue() {
        delete[] data;
    }
    
    ArrayQueue(const ArrayQueue& other) 
        : capacity_(other.capacity_), front_(0), rear_(0), size_(0) {
        data = new T[capacity_];
        for (size_t i = 0; i < other.size_; ++i) {
            enqueue(other.data[(other.front_ + i) % other.capacity_]);
        }
    }
    
    ArrayQueue& operator=(const ArrayQueue& other) {
        if (this != &other) {
            delete[] data;
            capacity_ = other.capacity_;
            front_ = rear_ = size_ = 0;
            data = new T[capacity_];
            for (size_t i = 0; i < other.size_; ++i) {
                enqueue(other.data[(other.front_ + i) % other.capacity_]);
            }
        }
        return *this;
    }
    
    void enqueue(const T& value) {
        if (size_ >= capacity_) {
            resize(2 * capacity_);
        }
        data[rear_] = value;
        rear_ = (rear_ + 1) % capacity_;
        ++size_;
    }
    
    T dequeue() {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        T value = data[front_];
        front_ = (front_ + 1) % capacity_;
        --size_;
        return value;
    }
    
    T& front() {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return data[front_];
    }
    
    const T& front() const {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return data[front_];
    }
    
    T& back() {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return data[(rear_ - 1 + capacity_) % capacity_];
    }
    
    const T& back() const {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return data[(rear_ - 1 + capacity_) % capacity_];
    }
    
    bool is_empty() const {
        return size_ == 0;
    }
    
    bool is_full() const {
        return size_ == capacity_;
    }
    
    size_t size() const {
        return size_;
    }
    
    void clear() {
        front_ = rear_ = size_ = 0;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const ArrayQueue& queue) {
        os << "[";
        for (size_t i = 0; i < queue.size_; ++i) {
            if (i > 0) os << ", ";
            os << queue.data[(queue.front_ + i) % queue.capacity_];
        }
        os << "]";
        return os;
    }
};

template<typename T>
class LinkedListQueue {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };
    
    Node* head_;
    Node* tail_;
    size_t size_;
    
public:
    LinkedListQueue() : head_(nullptr), tail_(nullptr), size_(0) {}
    
    ~LinkedListQueue() {
        clear();
    }
    
    LinkedListQueue(const LinkedListQueue& other) : head_(nullptr), tail_(nullptr), size_(0) {
        Node* current = other.head_;
        while (current) {
            enqueue(current->data);
            current = current->next;
        }
    }
    
    LinkedListQueue& operator=(const LinkedListQueue& other) {
        if (this != &other) {
            clear();
            Node* current = other.head_;
            while (current) {
                enqueue(current->data);
                current = current->next;
            }
        }
        return *this;
    }
    
    void enqueue(const T& value) {
        Node* new_node = new Node(value);
        
        if (is_empty()) {
            head_ = tail_ = new_node;
        } else {
            tail_->next = new_node;
            tail_ = new_node;
        }
        ++size_;
    }
    
    T dequeue() {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        
        Node* temp = head_;
        T value = temp->data;
        head_ = head_->next;
        
        if (!head_) {
            tail_ = nullptr;
        }
        
        delete temp;
        --size_;
        return value;
    }
    
    T& front() {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return head_->data;
    }
    
    const T& front() const {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return head_->data;
    }
    
    T& back() {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return tail_->data;
    }
    
    const T& back() const {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return tail_->data;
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
        head_ = tail_ = nullptr;
        size_ = 0;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const LinkedListQueue& queue) {
        os << "[";
        Node* current = queue.head_;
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
class CircularQueue {
private:
    T* data;
    size_t capacity_;
    size_t front_;
    size_t rear_;
    size_t size_;
    
public:
    CircularQueue(size_t capacity) 
        : capacity_(capacity), front_(0), rear_(0), size_(0) {
        data = new T[capacity_];
    }
    
    ~CircularQueue() {
        delete[] data;
    }
    
    void enqueue(const T& value) {
        if (is_full()) {
            throw std::runtime_error("Queue is full");
        }
        data[rear_] = value;
        rear_ = (rear_ + 1) % capacity_;
        ++size_;
    }
    
    T dequeue() {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        T value = data[front_];
        front_ = (front_ + 1) % capacity_;
        --size_;
        return value;
    }
    
    T& front() {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return data[front_];
    }
    
    const T& front() const {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return data[front_];
    }
    
    bool is_empty() const {
        return size_ == 0;
    }
    
    bool is_full() const {
        return size_ == capacity_;
    }
    
    size_t size() const {
        return size_;
    }
    
    size_t capacity() const {
        return capacity_;
    }
    
    void clear() {
        front_ = rear_ = size_ = 0;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const CircularQueue& queue) {
        os << "[";
        for (size_t i = 0; i < queue.size_; ++i) {
            if (i > 0) os << ", ";
            os << queue.data[(queue.front_ + i) % queue.capacity_];
        }
        os << "]";
        return os;
    }
};

template<typename T>
class PriorityQueue {
private:
    struct Node {
        T data;
        int priority;
        Node* next;
        Node(const T& value, int prio) : data(value), priority(prio), next(nullptr) {}
    };
    
    Node* head_;
    size_t size_;
    
public:
    PriorityQueue() : head_(nullptr), size_(0) {}
    
    ~PriorityQueue() {
        clear();
    }
    
    void enqueue(const T& value, int priority) {
        Node* new_node = new Node(value, priority);
        
        if (!head_ || priority > head_->priority) {
            new_node->next = head_;
            head_ = new_node;
        } else {
            Node* current = head_;
            while (current->next && current->next->priority >= priority) {
                current = current->next;
            }
            new_node->next = current->next;
            current->next = new_node;
        }
        ++size_;
    }
    
    T dequeue() {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        
        Node* temp = head_;
        T value = temp->data;
        head_ = head_->next;
        delete temp;
        --size_;
        return value;
    }
    
    T& front() {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return head_->data;
    }
    
    const T& front() const {
        if (is_empty()) {
            throw std::runtime_error("Queue is empty");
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
    
    friend std::ostream& operator<<(std::ostream& os, const PriorityQueue& queue) {
        os << "[";
        Node* current = queue.head_;
        while (current) {
            os << current->data << "(" << current->priority << ")";
            if (current->next) os << " -> ";
            current = current->next;
        }
        os << "]";
        return os;
    }
};

template<typename T>
class Deque {
private:
    struct Node {
        T data;
        Node* next;
        Node* prev;
        Node(const T& value) : data(value), next(nullptr), prev(nullptr) {}
    };
    
    Node* head_;
    Node* tail_;
    size_t size_;
    
public:
    Deque() : head_(nullptr), tail_(nullptr), size_(0) {}
    
    ~Deque() {
        clear();
    }
    
    void push_front(const T& value) {
        Node* new_node = new Node(value);
        
        if (is_empty()) {
            head_ = tail_ = new_node;
        } else {
            new_node->next = head_;
            head_->prev = new_node;
            head_ = new_node;
        }
        ++size_;
    }
    
    void push_back(const T& value) {
        Node* new_node = new Node(value);
        
        if (is_empty()) {
            head_ = tail_ = new_node;
        } else {
            new_node->prev = tail_;
            tail_->next = new_node;
            tail_ = new_node;
        }
        ++size_;
    }
    
    T pop_front() {
        if (is_empty()) {
            throw std::runtime_error("Deque is empty");
        }
        
        Node* temp = head_;
        T value = temp->data;
        head_ = head_->next;
        
        if (head_) {
            head_->prev = nullptr;
        } else {
            tail_ = nullptr;
        }
        
        delete temp;
        --size_;
        return value;
    }
    
    T pop_back() {
        if (is_empty()) {
            throw std::runtime_error("Deque is empty");
        }
        
        Node* temp = tail_;
        T value = temp->data;
        tail_ = tail_->prev;
        
        if (tail_) {
            tail_->next = nullptr;
        } else {
            head_ = nullptr;
        }
        
        delete temp;
        --size_;
        return value;
    }
    
    T& front() {
        if (is_empty()) {
            throw std::runtime_error("Deque is empty");
        }
        return head_->data;
    }
    
    const T& front() const {
        if (is_empty()) {
            throw std::runtime_error("Deque is empty");
        }
        return head_->data;
    }
    
    T& back() {
        if (is_empty()) {
            throw std::runtime_error("Deque is empty");
        }
        return tail_->data;
    }
    
    const T& back() const {
        if (is_empty()) {
            throw std::runtime_error("Deque is empty");
        }
        return tail_->data;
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
        head_ = tail_ = nullptr;
        size_ = 0;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const Deque& deque) {
        os << "[";
        Node* current = deque.head_;
        while (current) {
            os << current->data;
            if (current->next) os << " <-> ";
            current = current->next;
        }
        os << "]";
        return os;
    }
}; 