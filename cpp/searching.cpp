#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

template<typename T>
int linear_search(const std::vector<T>& arr, const T& target) {
    for (size_t i = 0; i < arr.size(); ++i) {
        if (arr[i] == target) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

template<typename T>
int binary_search(const std::vector<T>& arr, const T& target) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

template<typename T>
int binary_search_recursive(const std::vector<T>& arr, const T& target, int left, int right) {
    if (left > right) {
        return -1;
    }
    
    int mid = left + (right - left) / 2;
    
    if (arr[mid] == target) {
        return mid;
    } else if (arr[mid] < target) {
        return binary_search_recursive(arr, target, mid + 1, right);
    } else {
        return binary_search_recursive(arr, target, left, mid - 1);
    }
}

template<typename T>
int binary_search_recursive(const std::vector<T>& arr, const T& target) {
    return binary_search_recursive(arr, target, 0, static_cast<int>(arr.size()) - 1);
}

template<typename T>
int jump_search(const std::vector<T>& arr, const T& target) {
    size_t n = arr.size();
    if (n == 0) return -1;
    
    size_t step = static_cast<size_t>(std::sqrt(n));
    size_t prev = 0;
    
    while (prev < n && arr[std::min(step, n) - 1] < target) {
        prev = step;
        step += static_cast<size_t>(std::sqrt(n));
        if (prev >= n) {
            return -1;
        }
    }
    
    while (prev < std::min(step, n)) {
        if (arr[prev] == target) {
            return static_cast<int>(prev);
        }
        ++prev;
    }
    
    return -1;
}

template<typename T>
int interpolation_search(const std::vector<T>& arr, const T& target) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    
    while (left <= right && target >= arr[left] && target <= arr[right]) {
        if (left == right) {
            if (arr[left] == target) {
                return left;
            }
            return -1;
        }
        
        int pos = left + static_cast<int>(((right - left) * (target - arr[left])) / (arr[right] - arr[left]));
        
        if (arr[pos] == target) {
            return pos;
        } else if (arr[pos] < target) {
            left = pos + 1;
        } else {
            right = pos - 1;
        }
    }
    
    return -1;
}

template<typename T>
int exponential_search(const std::vector<T>& arr, const T& target) {
    size_t n = arr.size();
    if (n == 0) return -1;
    
    if (arr[0] == target) return 0;
    
    size_t i = 1;
    while (i < n && arr[i] <= target) {
        i *= 2;
    }
    
    return binary_search_recursive(arr, target, i / 2, std::min(i, n - 1));
}

template<typename T>
int fibonacci_search(const std::vector<T>& arr, const T& target) {
    size_t n = arr.size();
    if (n == 0) return -1;
    
    int fib2 = 0;
    int fib1 = 1;
    int fib = fib1 + fib2;
    
    while (fib < static_cast<int>(n)) {
        fib2 = fib1;
        fib1 = fib;
        fib = fib1 + fib2;
    }
    
    int offset = -1;
    
    while (fib > 1) {
        int i = std::min(offset + fib2, static_cast<int>(n) - 1);
        
        if (arr[i] < target) {
            fib = fib1;
            fib1 = fib2;
            fib2 = fib - fib1;
            offset = i;
        } else if (arr[i] > target) {
            fib = fib2;
            fib1 = fib1 - fib2;
            fib2 = fib - fib1;
        } else {
            return i;
        }
    }
    
    if (fib1 && offset < static_cast<int>(n) - 1 && arr[offset + 1] == target) {
        return offset + 1;
    }
    
    return -1;
}

template<typename T>
int ternary_search(const std::vector<T>& arr, const T& target) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    
    while (left <= right) {
        int mid1 = left + (right - left) / 3;
        int mid2 = right - (right - left) / 3;
        
        if (arr[mid1] == target) {
            return mid1;
        } else if (arr[mid2] == target) {
            return mid2;
        } else if (arr[mid1] > target) {
            right = mid1 - 1;
        } else if (arr[mid2] < target) {
            left = mid2 + 1;
        } else {
            left = mid1 + 1;
            right = mid2 - 1;
        }
    }
    
    return -1;
}

template<typename T>
int find_first_occurrence(const std::vector<T>& arr, const T& target) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    int result = -1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {
            result = mid;
            right = mid - 1;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return result;
}

template<typename T>
int find_last_occurrence(const std::vector<T>& arr, const T& target) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    int result = -1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {
            result = mid;
            left = mid + 1;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return result;
}

template<typename T>
T find_floor(const std::vector<T>& arr, const T& target) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    T result = -1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] <= target) {
            result = arr[mid];
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return result;
}

template<typename T>
T find_ceiling(const std::vector<T>& arr, const T& target) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    T result = -1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] >= target) {
            result = arr[mid];
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    
    return result;
}

template<typename T>
T find_minimum_in_rotated_sorted(const std::vector<T>& arr) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    
    while (left < right) {
        int mid = left + (right - left) / 2;
        
        if (arr[mid] > arr[right]) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    
    return arr[left];
}

template<typename T>
int search_in_rotated_sorted(const std::vector<T>& arr, const T& target) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (arr[mid] == target) {
            return mid;
        }
        
        if (arr[left] <= arr[mid]) {
            if (arr[left] <= target && target < arr[mid]) {
                right = mid - 1;
            } else {
                left = mid + 1;
            }
        } else {
            if (arr[mid] < target && target <= arr[right]) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
    }
    
    return -1;
}

template<typename T>
int find_peak_element(const std::vector<T>& arr) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    
    while (left < right) {
        int mid = left + (right - left) / 2;
        
        if (arr[mid] > arr[mid + 1]) {
            right = mid;
        } else {
            left = mid + 1;
        }
    }
    
    return left;
}

template<typename T>
T find_kth_smallest(std::vector<T>& arr, int k) {
    auto partition = [](std::vector<T>& arr, int left, int right, int pivot_index) -> int {
        T pivot = arr[pivot_index];
        std::swap(arr[pivot_index], arr[right]);
        
        int store_index = left;
        for (int i = left; i < right; ++i) {
            if (arr[i] < pivot) {
                std::swap(arr[store_index], arr[i]);
                ++store_index;
            }
        }
        std::swap(arr[right], arr[store_index]);
        return store_index;
    };
    
    auto quick_select = [&](std::vector<T>& arr, int left, int right, int k) -> T {
        if (left == right) {
            return arr[left];
        }
        
        int pivot_index = left + (right - left) / 2;
        pivot_index = partition(arr, left, right, pivot_index);
        
        if (k == pivot_index) {
            return arr[k];
        } else if (k < pivot_index) {
            return quick_select(arr, left, pivot_index - 1, k);
        } else {
            return quick_select(arr, pivot_index + 1, right, k);
        }
    };
    
    return quick_select(arr, 0, static_cast<int>(arr.size()) - 1, k - 1);
} 