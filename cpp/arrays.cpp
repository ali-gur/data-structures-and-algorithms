#include <iostream>
#include <vector>
#include <stdexcept>

template<typename T>
class DynamicArray {
private:
    T* data;
    size_t size_;
    size_t capacity_;
    
    void resize(size_t new_capacity) {
        T* new_data = new T[new_capacity];
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        capacity_ = new_capacity;
    }
    
public:
    DynamicArray(size_t initial_capacity = 10) 
        : size_(0), capacity_(initial_capacity) {
        data = new T[capacity_];
    }
    
    ~DynamicArray() {
        delete[] data;
    }
    
    DynamicArray(const DynamicArray& other) 
        : size_(other.size_), capacity_(other.capacity_) {
        data = new T[capacity_];
        for (size_t i = 0; i < size_; ++i) {
            data[i] = other.data[i];
        }
    }
    
    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            delete[] data;
            size_ = other.size_;
            capacity_ = other.capacity_;
            data = new T[capacity_];
            for (size_t i = 0; i < size_; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }
    
    T& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of bounds");
        }
        return data[index];
    }
    
    const T& operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of bounds");
        }
        return data[index];
    }
    
    void push_back(const T& value) {
        if (size_ >= capacity_) {
            resize(2 * capacity_);
        }
        data[size_++] = value;
    }
    
    void insert(size_t index, const T& value) {
        if (index > size_) {
            throw std::out_of_range("Index out of bounds");
        }
        
        if (size_ >= capacity_) {
            resize(2 * capacity_);
        }
        
        for (size_t i = size_; i > index; --i) {
            data[i] = data[i - 1];
        }
        data[index] = value;
        ++size_;
    }
    
    void remove(const T& value) {
        for (size_t i = 0; i < size_; ++i) {
            if (data[i] == value) {
                erase(i);
                return;
            }
        }
        throw std::runtime_error("Value not found");
    }
    
    T pop_back() {
        if (size_ == 0) {
            throw std::runtime_error("Array is empty");
        }
        return data[--size_];
    }
    
    void erase(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of bounds");
        }
        
        for (size_t i = index; i < size_ - 1; ++i) {
            data[i] = data[i + 1];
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
        size_ = 0;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const DynamicArray& arr) {
        os << "[";
        for (size_t i = 0; i < arr.size_; ++i) {
            if (i > 0) os << ", ";
            os << arr.data[i];
        }
        os << "]";
        return os;
    }
};


template<typename T>
class CircularBuffer {
private:
    T* buffer;
    size_t capacity_;
    size_t size_;
    size_t head_;
    size_t tail_;
    
public:
    CircularBuffer(size_t capacity) 
        : capacity_(capacity), size_(0), head_(0), tail_(0) {
        buffer = new T[capacity_];
    }
    
    ~CircularBuffer() {
        delete[] buffer;
    }
    
    void enqueue(const T& value) {
        if (is_full()) {
            head_ = (head_ + 1) % capacity_;
        }
        
        buffer[tail_] = value;
        tail_ = (tail_ + 1) % capacity_;
        
        if (!is_full()) {
            ++size_;
        }
    }
    
    T dequeue() {
        if (is_empty()) {
            throw std::runtime_error("Buffer is empty");
        }
        
        T value = buffer[head_];
        head_ = (head_ + 1) % capacity_;
        --size_;
        return value;
    }
    
    T& front() {
        if (is_empty()) {
            throw std::runtime_error("Buffer is empty");
        }
        return buffer[head_];
    }
    
    const T& front() const {
        if (is_empty()) {
            throw std::runtime_error("Buffer is empty");
        }
        return buffer[head_];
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
        head_ = tail_ = size_ = 0;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const CircularBuffer& cb) {
        os << "[";
        if (!cb.is_empty()) {
            size_t current = cb.head_;
            for (size_t i = 0; i < cb.size_; ++i) {
                if (i > 0) os << ", ";
                os << cb.buffer[current];
                current = (current + 1) % cb.capacity_;
            }
        }
        os << "]";
        return os;
    }
}; 