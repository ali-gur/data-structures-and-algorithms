#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

class UnionFind {
private:
    std::vector<int> parent_;
    std::vector<int> rank_;
    std::vector<int> size_;
    int count_;
    
public:
    UnionFind(int size) : count_(size) {
        parent_.resize(size);
        rank_.resize(size, 0);
        size_.resize(size, 1);
        
        for (int i = 0; i < size; ++i) {
            parent_[i] = i;
        }
    }
    
    int find(int x) {
        if (parent_[x] != x) {
            parent_[x] = find(parent_[x]);
        }
        return parent_[x];
    }
    
    void unite(int x, int y) {
        int root_x = find(x);
        int root_y = find(y);
        
        if (root_x == root_y) {
            return;
        }
        
        if (rank_[root_x] < rank_[root_y]) {
            std::swap(root_x, root_y);
        }
        
        parent_[root_y] = root_x;
        size_[root_x] += size_[root_y];
        
        if (rank_[root_x] == rank_[root_y]) {
            rank_[root_x]++;
        }
        
        count_--;
    }
    
    bool connected(int x, int y) {
        return find(x) == find(y);
    }
    
    int get_size(int x) {
        return size_[find(x)];
    }
    
    int get_count() const {
        return count_;
    }
    
    std::unordered_map<int, std::vector<int>> get_components() {
        std::unordered_map<int, std::vector<int>> components;
        for (int i = 0; i < static_cast<int>(parent_.size()); ++i) {
            int root = find(i);
            components[root].push_back(i);
        }
        return components;
    }
};

class UnionFindWithPathCompression {
private:
    std::vector<int> parent_;
    int count_;
    
public:
    UnionFindWithPathCompression(int size) : count_(size) {
        parent_.resize(size);
        for (int i = 0; i < size; ++i) {
            parent_[i] = i;
        }
    }
    
    int find(int x) {
        if (parent_[x] != x) {
            parent_[x] = find(parent_[x]);
        }
        return parent_[x];
    }
    
    void unite(int x, int y) {
        int root_x = find(x);
        int root_y = find(y);
        
        if (root_x != root_y) {
            parent_[root_y] = root_x;
            count_--;
        }
    }
    
    bool connected(int x, int y) {
        return find(x) == find(y);
    }
    
    int get_count() const {
        return count_;
    }
};

class UnionFindWithRank {
private:
    std::vector<int> parent_;
    std::vector<int> rank_;
    int count_;
    
public:
    UnionFindWithRank(int size) : count_(size) {
        parent_.resize(size);
        rank_.resize(size, 0);
        
        for (int i = 0; i < size; ++i) {
            parent_[i] = i;
        }
    }
    
    int find(int x) {
        if (parent_[x] != x) {
            parent_[x] = find(parent_[x]);
        }
        return parent_[x];
    }
    
    void unite(int x, int y) {
        int root_x = find(x);
        int root_y = find(y);
        
        if (root_x == root_y) {
            return;
        }
        
        if (rank_[root_x] < rank_[root_y]) {
            std::swap(root_x, root_y);
        }
        
        parent_[root_y] = root_x;
        
        if (rank_[root_x] == rank_[root_y]) {
            rank_[root_x]++;
        }
        
        count_--;
    }
    
    bool connected(int x, int y) {
        return find(x) == find(y);
    }
    
    int get_count() const {
        return count_;
    }
};

class UnionFindWithSize {
private:
    std::vector<int> parent_;
    std::vector<int> size_;
    int count_;
    
public:
    UnionFindWithSize(int size) : count_(size) {
        parent_.resize(size);
        size_.resize(size, 1);
        
        for (int i = 0; i < size; ++i) {
            parent_[i] = i;
        }
    }
    
    int find(int x) {
        if (parent_[x] != x) {
            parent_[x] = find(parent_[x]);
        }
        return parent_[x];
    }
    
    void unite(int x, int y) {
        int root_x = find(x);
        int root_y = find(y);
        
        if (root_x == root_y) {
            return;
        }
        
        if (size_[root_x] < size_[root_y]) {
            std::swap(root_x, root_y);
        }
        
        parent_[root_y] = root_x;
        size_[root_x] += size_[root_y];
        count_--;
    }
    
    bool connected(int x, int y) {
        return find(x) == find(y);
    }
    
    int get_size(int x) {
        return size_[find(x)];
    }
    
    int get_count() const {
        return count_;
    }
};

class UnionFindWithLazyUnion {
private:
    std::vector<int> parent_;
    int count_;
    
public:
    UnionFindWithLazyUnion(int size) : count_(size) {
        parent_.resize(size);
        for (int i = 0; i < size; ++i) {
            parent_[i] = i;
        }
    }
    
    int find(int x) {
        while (parent_[x] != x) {
            x = parent_[x];
        }
        return x;
    }
    
    void unite(int x, int y) {
        int root_x = find(x);
        int root_y = find(y);
        
        if (root_x != root_y) {
            parent_[root_y] = root_x;
            count_--;
        }
    }
    
    bool connected(int x, int y) {
        return find(x) == find(y);
    }
    
    int get_count() const {
        return count_;
    }
};

struct Edge {
    int u, v, weight;
    
    Edge(int u, int v, int weight) : u(u), v(v), weight(weight) {}
    
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

std::vector<Edge> kruskal_mst(const std::vector<Edge>& edges, int vertices) {
    UnionFind uf(vertices);
    std::vector<Edge> mst;
    
    std::vector<Edge> sorted_edges = edges;
    std::sort(sorted_edges.begin(), sorted_edges.end());
    
    for (const Edge& edge : sorted_edges) {
        if (!uf.connected(edge.u, edge.v)) {
            uf.unite(edge.u, edge.v);
            mst.push_back(edge);
        }
        
        if (uf.get_count() == 1) {
            break;
        }
    }
    
    return mst;
}

std::unordered_map<int, std::vector<int>> connected_components(const std::vector<std::vector<int>>& graph) {
    int vertices = static_cast<int>(graph.size());
    UnionFind uf(vertices);
    
    for (int u = 0; u < vertices; ++u) {
        for (int v : graph[u]) {
            uf.unite(u, v);
        }
    }
    
    return uf.get_components();
}

bool cycle_detection(const std::vector<std::pair<int, int>>& edges, int vertices) {
    UnionFind uf(vertices);
    
    for (const auto& edge : edges) {
        if (uf.connected(edge.first, edge.second)) {
            return true;
        }
        uf.unite(edge.first, edge.second);
    }
    
    return false;
}

std::pair<std::vector<Edge>, int> minimum_spanning_tree_kruskal(const std::vector<Edge>& edges, int vertices) {
    UnionFind uf(vertices);
    std::vector<Edge> mst;
    int total_weight = 0;
    
    std::vector<Edge> sorted_edges = edges;
    std::sort(sorted_edges.begin(), sorted_edges.end());
    
    for (const Edge& edge : sorted_edges) {
        if (!uf.connected(edge.u, edge.v)) {
            uf.unite(edge.u, edge.v);
            mst.push_back(edge);
            total_weight += edge.weight;
        }
        
        if (uf.get_count() == 1) {
            break;
        }
    }
    
    return {mst, total_weight};
}

template<typename T>
class UnionFindGeneric {
private:
    std::unordered_map<T, T> parent_;
    std::unordered_map<T, int> rank_;
    std::unordered_map<T, int> size_;
    int count_;
    
public:
    UnionFindGeneric() : count_(0) {}
    
    void make_set(const T& x) {
        if (parent_.find(x) == parent_.end()) {
            parent_[x] = x;
            rank_[x] = 0;
            size_[x] = 1;
            count_++;
        }
    }
    
    T find(const T& x) {
        if (parent_.find(x) == parent_.end()) {
            return T();
        }
        
        if (parent_[x] != x) {
            parent_[x] = find(parent_[x]);
        }
        return parent_[x];
    }
    
    void unite(const T& x, const T& y) {
        T root_x = find(x);
        T root_y = find(y);
        
        if (root_x == root_y) {
            return;
        }
        
        if (rank_[root_x] < rank_[root_y]) {
            std::swap(root_x, root_y);
        }
        
        parent_[root_y] = root_x;
        size_[root_x] += size_[root_y];
        
        if (rank_[root_x] == rank_[root_y]) {
            rank_[root_x]++;
        }
        
        count_--;
    }
    
    bool connected(const T& x, const T& y) {
        return find(x) == find(y);
    }
    
    int get_size(const T& x) {
        T root = find(x);
        return size_.find(root) != size_.end() ? size_[root] : 0;
    }
    
    int get_count() const {
        return count_;
    }
    
    std::unordered_map<T, std::vector<T>> get_components() {
        std::unordered_map<T, std::vector<T>> components;
        for (const auto& pair : parent_) {
            T root = find(pair.first);
            components[root].push_back(pair.first);
        }
        return components;
    }
}; 