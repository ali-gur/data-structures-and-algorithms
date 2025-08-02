#include <iostream>
#include <vector>
#include <algorithm>
#include <random>

template<typename T>
void bubble_sort(std::vector<T>& arr) {
    size_t n = arr.size();
    for (size_t i = 0; i < n; ++i) {
        bool swapped = false;
        for (size_t j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

template<typename T>
void selection_sort(std::vector<T>& arr) {
    size_t n = arr.size();
    for (size_t i = 0; i < n; ++i) {
        size_t min_idx = i;
        for (size_t j = i + 1; j < n; ++j) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        std::swap(arr[i], arr[min_idx]);
    }
}

template<typename T>
void insertion_sort(std::vector<T>& arr) {
    size_t n = arr.size();
    for (size_t i = 1; i < n; ++i) {
        T key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

template<typename T>
void merge(std::vector<T>& arr, size_t left, size_t mid, size_t right) {
    std::vector<T> left_arr(arr.begin() + left, arr.begin() + mid + 1);
    std::vector<T> right_arr(arr.begin() + mid + 1, arr.begin() + right + 1);
    
    size_t i = 0, j = 0, k = left;
    
    while (i < left_arr.size() && j < right_arr.size()) {
        if (left_arr[i] <= right_arr[j]) {
            arr[k] = left_arr[i];
            ++i;
        } else {
            arr[k] = right_arr[j];
            ++j;
        }
        ++k;
    }
    
    while (i < left_arr.size()) {
        arr[k] = left_arr[i];
        ++i;
        ++k;
    }
    
    while (j < right_arr.size()) {
        arr[k] = right_arr[j];
        ++j;
        ++k;
    }
}

template<typename T>
void merge_sort(std::vector<T>& arr, size_t left, size_t right) {
    if (left < right) {
        size_t mid = left + (right - left) / 2;
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

template<typename T>
void merge_sort(std::vector<T>& arr) {
    if (!arr.empty()) {
        merge_sort(arr, 0, arr.size() - 1);
    }
}

template<typename T>
size_t partition(std::vector<T>& arr, size_t low, size_t high) {
    T pivot = arr[high];
    size_t i = low;
    
    for (size_t j = low; j < high; ++j) {
        if (arr[j] <= pivot) {
            std::swap(arr[i], arr[j]);
            ++i;
        }
    }
    std::swap(arr[i], arr[high]);
    return i;
}

template<typename T>
void quick_sort(std::vector<T>& arr, size_t low, size_t high) {
    if (low < high) {
        size_t pi = partition(arr, low, high);
        if (pi > 0) quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

template<typename T>
void quick_sort(std::vector<T>& arr) {
    if (!arr.empty()) {
        quick_sort(arr, 0, arr.size() - 1);
    }
}

template<typename T>
void heapify(std::vector<T>& arr, size_t n, size_t i) {
    size_t largest = i;
    size_t left = 2 * i + 1;
    size_t right = 2 * i + 2;
    
    if (left < n && arr[left] > arr[largest]) {
        largest = left;
    }
    
    if (right < n && arr[right] > arr[largest]) {
        largest = right;
    }
    
    if (largest != i) {
        std::swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

template<typename T>
void heap_sort(std::vector<T>& arr) {
    size_t n = arr.size();
    
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapify(arr, n, i);
    }
    
    for (size_t i = n - 1; i > 0; --i) {
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

template<typename T>
void counting_sort(std::vector<T>& arr) {
    if (arr.empty()) return;
    
    T max_val = *std::max_element(arr.begin(), arr.end());
    T min_val = *std::min_element(arr.begin(), arr.end());
    size_t range = max_val - min_val + 1;
    
    std::vector<size_t> count(range, 0);
    std::vector<T> output(arr.size());
    
    for (const T& num : arr) {
        count[num - min_val]++;
    }
    
    for (size_t i = 1; i < range; ++i) {
        count[i] += count[i - 1];
    }
    
    for (int i = arr.size() - 1; i >= 0; --i) {
        output[count[arr[i] - min_val] - 1] = arr[i];
        count[arr[i] - min_val]--;
    }
    
    arr = output;
}

template<typename T>
void counting_sort_by_digit(std::vector<T>& arr, int exp) {
    size_t n = arr.size();
    std::vector<T> output(n);
    std::vector<int> count(10, 0);
    
    for (size_t i = 0; i < n; ++i) {
        count[(arr[i] / exp) % 10]++;
    }
    
    for (int i = 1; i < 10; ++i) {
        count[i] += count[i - 1];
    }
    
    for (int i = n - 1; i >= 0; --i) {
        output[count[(arr[i] / exp) % 10] - 1] = arr[i];
        count[(arr[i] / exp) % 10]--;
    }
    
    arr = output;
}

template<typename T>
void radix_sort(std::vector<T>& arr) {
    if (arr.empty()) return;
    
    T max_val = *std::max_element(arr.begin(), arr.end());
    
    for (int exp = 1; max_val / exp > 0; exp *= 10) {
        counting_sort_by_digit(arr, exp);
    }
}

template<typename T>
void bucket_sort(std::vector<T>& arr) {
    if (arr.empty()) return;
    
    size_t n = arr.size();
    std::vector<std::vector<T>> buckets(n);
    
    for (const T& num : arr) {
        size_t index = static_cast<size_t>(n * num);
        if (index == n) index = n - 1;
        buckets[index].push_back(num);
    }
    
    for (auto& bucket : buckets) {
        std::sort(bucket.begin(), bucket.end());
    }
    
    size_t index = 0;
    for (const auto& bucket : buckets) {
        for (const T& num : bucket) {
            arr[index++] = num;
        }
    }
}

template<typename T>
void shell_sort(std::vector<T>& arr) {
    size_t n = arr.size();
    for (size_t gap = n / 2; gap > 0; gap /= 2) {
        for (size_t i = gap; i < n; ++i) {
            T temp = arr[i];
            size_t j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}

template<typename T>
bool is_sorted(const std::vector<T>& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }
    return true;
}

template<typename T>
void print_array(const std::vector<T>& arr) {
    for (const T& element : arr) {
        std::cout << element << " ";
    }
    std::cout << std::endl;
} 