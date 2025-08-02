class DynamicArray:
    def __init__(self, initial_capacity=10):
        self.capacity = initial_capacity
        self.size = 0
        self.data = [None] * initial_capacity
    
    def __len__(self):
        return self.size
    
    def __getitem__(self, index):
        if not 0 <= index < self.size:
            raise IndexError("Index out of bounds")
        return self.data[index]
    
    def __setitem__(self, index, value):
        if not 0 <= index < self.size:
            raise IndexError("Index out of bounds")
        self.data[index] = value
    
    def append(self, value):
        if self.size >= self.capacity:
            self._resize(2 * self.capacity)
        self.data[self.size] = value
        self.size += 1
    
    def insert(self, index, value):
        if index < 0 or index > self.size:
            raise IndexError("Index out of bounds")
        
        if self.size >= self.capacity:
            self._resize(2 * self.capacity)
        
        for i in range(self.size, index, -1):
            self.data[i] = self.data[i - 1]
        
        self.data[index] = value
        self.size += 1
    
    def remove(self, value):
        for i in range(self.size):
            if self.data[i] == value:
                self.pop(i)
                return
        raise ValueError("Value not found")
    
    def pop(self, index=None):
        if index is None:
            index = self.size - 1
        
        if not 0 <= index < self.size:
            raise IndexError("Index out of bounds")
        
        value = self.data[index]
        for i in range(index, self.size - 1):
            self.data[i] = self.data[i + 1]
        
        self.size -= 1
        return value
    
    def _resize(self, new_capacity):
        new_data = [None] * new_capacity
        for i in range(self.size):
            new_data[i] = self.data[i]
        self.data = new_data
        self.capacity = new_capacity
    
    def __str__(self):
        return str(self.data[:self.size])


class CircularBuffer:
    def __init__(self, capacity):
        self.capacity = capacity
        self.buffer = [None] * capacity
        self.head = 0
        self.tail = 0
        self.size = 0
    
    def enqueue(self, value):
        if self.is_full():
            self.head = (self.head + 1) % self.capacity
        
        self.buffer[self.tail] = value
        self.tail = (self.tail + 1) % self.capacity
        
        if not self.is_full():
            self.size += 1
    
    def dequeue(self):
        if self.is_empty():
            raise IndexError("Buffer is empty")
        
        value = self.buffer[self.head]
        self.head = (self.head + 1) % self.capacity
        self.size -= 1
        return value
    
    def peek(self):
        if self.is_empty():
            raise IndexError("Buffer is empty")
        return self.buffer[self.head]
    
    def is_empty(self):
        return self.size == 0
    
    def is_full(self):
        return self.size == self.capacity
    
    def __len__(self):
        return self.size 