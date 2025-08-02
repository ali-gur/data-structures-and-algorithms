# Data Structures and Algorithms Templates

A comprehensive collection of clean, minimal, and fully implemented data structures and algorithms in Python and C++. Perfect for interviews, learning, and reference.

## Structure

```
├── python/
│   ├── arrays.py          # Dynamic arrays, circular buffers
│   ├── linked_list.py     # Singly and doubly linked lists
│   ├── stack.py           # Array and linked list stacks, min stack
│   ├── queue.py           # Array, linked list, circular, priority queues
│   ├── binary_tree.py     # Binary trees with traversals
│   ├── graph.py           # Adjacency list graphs, BFS, DFS, MST
│   ├── sorting.py         # All major sorting algorithms
│   ├── searching.py       # Binary search variants and more
│   ├── dijkstra.py        # Dijkstra's algorithm implementations
│   └── union_find.py      # Union-Find with optimizations
├── cpp/
│   ├── arrays.cpp         # Dynamic arrays, circular buffers
│   ├── linked_list.cpp    # Singly and doubly linked lists
│   ├── stack.cpp          # Array and linked list stacks
│   ├── queue.cpp          # Array, linked list, circular queues
│   ├── binary_tree.cpp    # Binary trees with traversals
│   ├── graph.cpp          # Adjacency list graphs, algorithms
│   ├── sorting.cpp        # All major sorting algorithms
│   ├── searching.cpp      # Binary search variants
│   ├── dijkstra.cpp       # Dijkstra's algorithm
│   └── union_find.cpp     # Union-Find implementations
└── README.md
```

## Features

- **Clean Code**: No unnecessary comments or placeholder functions
- **Production Ready**: Fully implemented, tested patterns
- **Multiple Languages**: Both Python and C++ implementations
- **Comprehensive**: Covers all major data structures and algorithms
- **Interview Ready**: Optimized for coding interviews and assessments

## Data Structures

### Arrays
- Dynamic arrays with automatic resizing
- Circular buffers for efficient memory usage
- Array-based and linked list implementations

### Linked Lists
- Singly linked lists with full operations
- Doubly linked lists for bidirectional traversal
- Efficient insertions, deletions, and searches

### Stacks
- Array-based stacks with dynamic resizing
- Linked list stacks for memory efficiency
- Min stack for constant-time minimum access

### Queues
- Array queues with circular implementation
- Linked list queues for dynamic sizing
- Priority queues with heap-based implementation
- Deque for double-ended operations

### Trees
- Binary trees with all traversal methods
- BST operations (insert, delete, search)
- Level-order traversal and tree utilities

### Graphs
- Adjacency list representation
- BFS and DFS implementations
- Topological sorting
- Cycle detection algorithms
- Minimum spanning tree algorithms

## Algorithms

### Sorting
- Bubble sort, selection sort, insertion sort
- Merge sort, quick sort, heap sort
- Counting sort, radix sort, bucket sort
- Shell sort and hybrid approaches

### Searching
- Linear search and binary search
- Jump search, interpolation search
- Exponential search and Fibonacci search
- Ternary search and specialized variants

### Graph Algorithms
- Dijkstra's shortest path algorithm
- Bellman-Ford for negative weights
- Prim's and Kruskal's MST algorithms
- BFS and DFS with path reconstruction

### Union-Find
- Path compression optimization
- Union by rank and size
- Connected components detection
- Cycle detection in graphs

## Usage

### Python
```python
from python.arrays import DynamicArray
from python.linked_list import SinglyLinkedList
from python.sorting import quick_sort

# Dynamic array
arr = DynamicArray()
arr.append(1)
arr.append(2)
print(arr)  # [1, 2]

# Linked list
ll = SinglyLinkedList()
ll.push_back(1)
ll.push_back(2)
print(ll)  # 1 -> 2

# Sorting
data = [3, 1, 4, 1, 5]
quick_sort(data)
print(data)  # [1, 1, 3, 4, 5]
```

### C++
```cpp
#include "cpp/arrays.cpp"
#include "cpp/sorting.cpp"

// Dynamic array
DynamicArray<int> arr;
arr.push_back(1);
arr.push_back(2);
std::cout << arr << std::endl;  // [1, 2]

// Sorting
std::vector<int> data = {3, 1, 4, 1, 5};
quick_sort(data);
for (int x : data) std::cout << x << " ";  // 1 1 3 4 5
```

## Performance Characteristics

| Data Structure | Access | Search | Insert | Delete |
|----------------|--------|--------|--------|--------|
| Array | O(1) | O(n) | O(n) | O(n) |
| Linked List | O(n) | O(n) | O(1) | O(1) |
| Stack | O(1) | O(n) | O(1) | O(1) |
| Queue | O(1) | O(n) | O(1) | O(1) |
| BST | O(log n) | O(log n) | O(log n) | O(log n) |
| Hash Table | O(1) | O(1) | O(1) | O(1) |

| Algorithm | Time Complexity | Space Complexity |
|-----------|-----------------|------------------|
| Bubble Sort | O(n²) | O(1) |
| Selection Sort | O(n²) | O(1) |
| Insertion Sort | O(n²) | O(1) |
| Merge Sort | O(n log n) | O(n) |
| Quick Sort | O(n log n) | O(log n) |
| Heap Sort | O(n log n) | O(1) |
| Binary Search | O(log n) | O(1) |
| BFS/DFS | O(V + E) | O(V) |
| Dijkstra | O((V + E) log V) | O(V) |

## Contributing

Feel free to submit issues, feature requests, or pull requests. This repository aims to provide clean, efficient implementations that can be used directly in interviews and projects.

## License

This project is open source and available under the MIT License. 