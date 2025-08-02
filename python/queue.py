from collections import deque
import heapq


class ArrayQueue:
    def __init__(self, capacity=10):
        self.capacity = capacity
        self.data = [None] * capacity
        self.front = 0
        self.rear = -1
        self.size = 0
    
    def enqueue(self, item):
        if self.is_full():
            self._resize(2 * self.capacity)
        
        self.rear = (self.rear + 1) % self.capacity
        self.data[self.rear] = item
        self.size += 1
    
    def dequeue(self):
        if self.is_empty():
            raise IndexError("Queue is empty")
        
        item = self.data[self.front]
        self.data[self.front] = None
        self.front = (self.front + 1) % self.capacity
        self.size -= 1
        return item
    
    def peek(self):
        if self.is_empty():
            raise IndexError("Queue is empty")
        return self.data[self.front]
    
    def is_empty(self):
        return self.size == 0
    
    def is_full(self):
        return self.size == self.capacity
    
    def size(self):
        return self.size
    
    def _resize(self, new_capacity):
        new_data = [None] * new_capacity
        for i in range(self.size):
            new_data[i] = self.data[(self.front + i) % self.capacity]
        self.data = new_data
        self.front = 0
        self.rear = self.size - 1
        self.capacity = new_capacity
    
    def __str__(self):
        result = []
        for i in range(self.size):
            result.append(str(self.data[(self.front + i) % self.capacity]))
        return " -> ".join(result)


class LinkedListQueue:
    def __init__(self):
        self.head = None
        self.tail = None
        self.size = 0
    
    def enqueue(self, item):
        new_node = Node(item)
        if self.is_empty():
            self.head = new_node
            self.tail = new_node
        else:
            self.tail.next = new_node
            self.tail = new_node
        self.size += 1
    
    def dequeue(self):
        if self.is_empty():
            raise IndexError("Queue is empty")
        
        item = self.head.data
        self.head = self.head.next
        if self.head is None:
            self.tail = None
        self.size -= 1
        return item
    
    def peek(self):
        if self.is_empty():
            raise IndexError("Queue is empty")
        return self.head.data
    
    def is_empty(self):
        return self.head is None
    
    def size(self):
        return self.size
    
    def __str__(self):
        result = []
        current = self.head
        while current:
            result.append(str(current.data))
            current = current.next
        return " -> ".join(result)


class CircularQueue:
    def __init__(self, capacity):
        self.capacity = capacity
        self.data = [None] * capacity
        self.front = 0
        self.rear = -1
        self.size = 0
    
    def enqueue(self, item):
        if self.is_full():
            raise IndexError("Queue is full")
        
        self.rear = (self.rear + 1) % self.capacity
        self.data[self.rear] = item
        self.size += 1
    
    def dequeue(self):
        if self.is_empty():
            raise IndexError("Queue is empty")
        
        item = self.data[self.front]
        self.data[self.front] = None
        self.front = (self.front + 1) % self.capacity
        self.size -= 1
        return item
    
    def peek(self):
        if self.is_empty():
            raise IndexError("Queue is empty")
        return self.data[self.front]
    
    def is_empty(self):
        return self.size == 0
    
    def is_full(self):
        return self.size == self.capacity
    
    def size(self):
        return self.size
    
    def __str__(self):
        result = []
        for i in range(self.size):
            result.append(str(self.data[(self.front + i) % self.capacity]))
        return " -> ".join(result)


class PriorityQueue:
    def __init__(self):
        self.heap = []
        self.size = 0
    
    def enqueue(self, item, priority):
        heapq.heappush(self.heap, (priority, self.size, item))
        self.size += 1
    
    def dequeue(self):
        if self.is_empty():
            raise IndexError("Queue is empty")
        
        priority, _, item = heapq.heappop(self.heap)
        return item
    
    def peek(self):
        if self.is_empty():
            raise IndexError("Queue is empty")
        return self.heap[0][2]
    
    def is_empty(self):
        return len(self.heap) == 0
    
    def size(self):
        return len(self.heap)
    
    def __str__(self):
        return str([item[2] for item in self.heap])


class Deque:
    def __init__(self):
        self.deque = deque()
    
    def append(self, item):
        self.deque.append(item)
    
    def appendleft(self, item):
        self.deque.appendleft(item)
    
    def pop(self):
        if self.is_empty():
            raise IndexError("Deque is empty")
        return self.deque.pop()
    
    def popleft(self):
        if self.is_empty():
            raise IndexError("Deque is empty")
        return self.deque.popleft()
    
    def peek(self):
        if self.is_empty():
            raise IndexError("Deque is empty")
        return self.deque[0]
    
    def peek_right(self):
        if self.is_empty():
            raise IndexError("Deque is empty")
        return self.deque[-1]
    
    def is_empty(self):
        return len(self.deque) == 0
    
    def size(self):
        return len(self.deque)
    
    def __str__(self):
        return str(list(self.deque)) 