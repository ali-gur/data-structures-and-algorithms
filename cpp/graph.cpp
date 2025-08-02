#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <unordered_set>
#include <unordered_map>
#include <stdexcept>

template<typename T>
class Graph {
private:
    std::unordered_map<T, std::vector<std::pair<T, int>>> graph_;
    bool directed_;
    
public:
    Graph(bool directed = false) : directed_(directed) {}
    
    void add_edge(const T& u, const T& v, int weight = 1) {
        graph_[u].push_back({v, weight});
        if (!directed_) {
            graph_[v].push_back({u, weight});
        }
    }
    
    void remove_edge(const T& u, const T& v) {
        auto& neighbors = graph_[u];
        neighbors.erase(
            std::remove_if(neighbors.begin(), neighbors.end(),
                [&v](const std::pair<T, int>& edge) { return edge.first == v; }),
            neighbors.end()
        );
        
        if (!directed_) {
            auto& neighbors_v = graph_[v];
            neighbors_v.erase(
                std::remove_if(neighbors_v.begin(), neighbors_v.end(),
                    [&u](const std::pair<T, int>& edge) { return edge.first == u; }),
                neighbors_v.end()
            );
        }
    }
    
    std::vector<std::pair<T, int>> get_neighbors(const T& vertex) const {
        auto it = graph_.find(vertex);
        return it != graph_.end() ? it->second : std::vector<std::pair<T, int>>();
    }
    
    std::vector<T> get_vertices() const {
        std::vector<T> vertices;
        for (const auto& pair : graph_) {
            vertices.push_back(pair.first);
        }
        return vertices;
    }
    
    std::vector<std::tuple<T, T, int>> get_edges() const {
        std::vector<std::tuple<T, T, int>> edges;
        std::unordered_set<std::string> seen;
        
        for (const auto& pair : graph_) {
            T u = pair.first;
            for (const auto& edge : pair.second) {
                T v = edge.first;
                int weight = edge.second;
                
                std::string key = directed_ ? 
                    std::to_string(u) + "->" + std::to_string(v) :
                    (u < v ? std::to_string(u) + "-" + std::to_string(v) : 
                             std::to_string(v) + "-" + std::to_string(u));
                
                if (seen.find(key) == seen.end()) {
                    edges.push_back({u, v, weight});
                    seen.insert(key);
                }
            }
        }
        return edges;
    }
    
    std::vector<T> bfs(const T& start) const {
        std::vector<T> result;
        std::unordered_set<T> visited;
        std::queue<T> q;
        
        if (graph_.find(start) == graph_.end()) {
            return result;
        }
        
        q.push(start);
        visited.insert(start);
        
        while (!q.empty()) {
            T vertex = q.front();
            q.pop();
            result.push_back(vertex);
            
            for (const auto& neighbor : get_neighbors(vertex)) {
                if (visited.find(neighbor.first) == visited.end()) {
                    visited.insert(neighbor.first);
                    q.push(neighbor.first);
                }
            }
        }
        
        return result;
    }
    
    std::vector<T> dfs(const T& start) const {
        std::vector<T> result;
        std::unordered_set<T> visited;
        
        if (graph_.find(start) == graph_.end()) {
            return result;
        }
        
        dfs_helper(start, visited, result);
        return result;
    }
    
    std::vector<T> topological_sort() const {
        if (!directed_) {
            throw std::runtime_error("Topological sort requires a directed graph");
        }
        
        std::unordered_map<T, int> in_degree;
        std::queue<T> q;
        std::vector<T> result;
        
        // Calculate in-degrees
        for (const auto& pair : graph_) {
            in_degree[pair.first] = 0;
        }
        
        for (const auto& pair : graph_) {
            for (const auto& edge : pair.second) {
                in_degree[edge.first]++;
            }
        }
        
        // Add vertices with in-degree 0
        for (const auto& pair : in_degree) {
            if (pair.second == 0) {
                q.push(pair.first);
            }
        }
        
        while (!q.empty()) {
            T vertex = q.front();
            q.pop();
            result.push_back(vertex);
            
            for (const auto& neighbor : get_neighbors(vertex)) {
                in_degree[neighbor.first]--;
                if (in_degree[neighbor.first] == 0) {
                    q.push(neighbor.first);
                }
            }
        }
        
        if (result.size() != graph_.size()) {
            throw std::runtime_error("Graph contains a cycle");
        }
        
        return result;
    }
    
    bool has_cycle() const {
        if (directed_) {
            return has_cycle_directed();
        } else {
            return has_cycle_undirected();
        }
    }
    
    bool is_connected() const {
        if (graph_.empty()) return true;
        
        T start = graph_.begin()->first;
        std::unordered_set<T> visited;
        dfs_helper(start, visited);
        
        return visited.size() == graph_.size();
    }
    
    size_t size() const {
        return graph_.size();
    }
    
    bool empty() const {
        return graph_.empty();
    }
    
    void clear() {
        graph_.clear();
    }
    
    friend std::ostream& operator<<(std::ostream& os, const Graph& graph) {
        for (const auto& pair : graph.graph_) {
            os << pair.first << ": ";
            for (size_t i = 0; i < pair.second.size(); ++i) {
                if (i > 0) os << ", ";
                os << pair.second[i].first << "(" << pair.second[i].second << ")";
            }
            os << std::endl;
        }
        return os;
    }
    
private:
    void dfs_helper(const T& vertex, std::unordered_set<T>& visited, std::vector<T>& result) const {
        visited.insert(vertex);
        result.push_back(vertex);
        
        for (const auto& neighbor : get_neighbors(vertex)) {
            if (visited.find(neighbor.first) == visited.end()) {
                dfs_helper(neighbor.first, visited, result);
            }
        }
    }
    
    void dfs_helper(const T& vertex, std::unordered_set<T>& visited) const {
        visited.insert(vertex);
        
        for (const auto& neighbor : get_neighbors(vertex)) {
            if (visited.find(neighbor.first) == visited.end()) {
                dfs_helper(neighbor.first, visited);
            }
        }
    }
    
    bool has_cycle_directed() const {
        std::unordered_set<T> visited;
        std::unordered_set<T> rec_stack;
        
        for (const auto& pair : graph_) {
            if (visited.find(pair.first) == visited.end()) {
                if (has_cycle_directed_helper(pair.first, visited, rec_stack)) {
                    return true;
                }
            }
        }
        return false;
    }
    
    bool has_cycle_directed_helper(const T& vertex, std::unordered_set<T>& visited, 
                                  std::unordered_set<T>& rec_stack) const {
        visited.insert(vertex);
        rec_stack.insert(vertex);
        
        for (const auto& neighbor : get_neighbors(vertex)) {
            if (visited.find(neighbor.first) == visited.end()) {
                if (has_cycle_directed_helper(neighbor.first, visited, rec_stack)) {
                    return true;
                }
            } else if (rec_stack.find(neighbor.first) != rec_stack.end()) {
                return true;
            }
        }
        
        rec_stack.erase(vertex);
        return false;
    }
    
    bool has_cycle_undirected() const {
        std::unordered_set<T> visited;
        
        for (const auto& pair : graph_) {
            if (visited.find(pair.first) == visited.end()) {
                if (has_cycle_undirected_helper(pair.first, visited, T())) {
                    return true;
                }
            }
        }
        return false;
    }
    
    bool has_cycle_undirected_helper(const T& vertex, std::unordered_set<T>& visited, 
                                    const T& parent) const {
        visited.insert(vertex);
        
        for (const auto& neighbor : get_neighbors(vertex)) {
            if (visited.find(neighbor.first) == visited.end()) {
                if (has_cycle_undirected_helper(neighbor.first, visited, vertex)) {
                    return true;
                }
            } else if (neighbor.first != parent) {
                return true;
            }
        }
        return false;
    }
};

template<typename T>
class WeightedGraph {
private:
    std::unordered_map<T, std::vector<std::pair<T, int>>> graph_;
    bool directed_;
    
public:
    WeightedGraph(bool directed = false) : directed_(directed) {}
    
    void add_edge(const T& u, const T& v, int weight) {
        graph_[u].push_back({v, weight});
        if (!directed_) {
            graph_[v].push_back({u, weight});
        }
    }
    
    std::unordered_map<T, int> dijkstra(const T& start) const {
        std::unordered_map<T, int> distances;
        std::priority_queue<std::pair<int, T>, std::vector<std::pair<int, T>>, 
                           std::greater<std::pair<int, T>>> pq;
        std::unordered_set<T> visited;
        
        if (graph_.find(start) == graph_.end()) {
            return distances;
        }
        
        for (const auto& pair : graph_) {
            distances[pair.first] = std::numeric_limits<int>::max();
        }
        distances[start] = 0;
        pq.push({0, start});
        
        while (!pq.empty()) {
            int dist = pq.top().first;
            T vertex = pq.top().second;
            pq.pop();
            
            if (visited.find(vertex) != visited.end()) {
                continue;
            }
            
            visited.insert(vertex);
            
            for (const auto& neighbor : get_neighbors(vertex)) {
                if (visited.find(neighbor.first) == visited.end()) {
                    int new_dist = dist + neighbor.second;
                    if (new_dist < distances[neighbor.first]) {
                        distances[neighbor.first] = new_dist;
                        pq.push({new_dist, neighbor.first});
                    }
                }
            }
        }
        
        return distances;
    }
    
    std::unordered_map<T, int> bellman_ford(const T& start) const {
        std::unordered_map<T, int> distances;
        
        if (graph_.find(start) == graph_.end()) {
            return distances;
        }
        
        for (const auto& pair : graph_) {
            distances[pair.first] = std::numeric_limits<int>::max();
        }
        distances[start] = 0;
        
        // Relax edges V-1 times
        for (size_t i = 0; i < graph_.size() - 1; ++i) {
            for (const auto& pair : graph_) {
                T u = pair.first;
                for (const auto& edge : pair.second) {
                    T v = edge.first;
                    int weight = edge.second;
                    
                    if (distances[u] != std::numeric_limits<int>::max() && 
                        distances[u] + weight < distances[v]) {
                        distances[v] = distances[u] + weight;
                    }
                }
            }
        }
        
        // Check for negative cycles
        for (const auto& pair : graph_) {
            T u = pair.first;
            for (const auto& edge : pair.second) {
                T v = edge.first;
                int weight = edge.second;
                
                if (distances[u] != std::numeric_limits<int>::max() && 
                    distances[u] + weight < distances[v]) {
                    throw std::runtime_error("Graph contains negative cycle");
                }
            }
        }
        
        return distances;
    }
    
    std::vector<std::tuple<T, T, int>> prim_mst() const {
        if (graph_.empty()) return {};
        
        std::vector<std::tuple<T, T, int>> mst;
        std::unordered_set<T> visited;
        std::priority_queue<std::tuple<int, T, T>, 
                           std::vector<std::tuple<int, T, T>>, 
                           std::greater<std::tuple<int, T, T>>> pq;
        
        T start = graph_.begin()->first;
        visited.insert(start);
        
        for (const auto& neighbor : get_neighbors(start)) {
            pq.push({neighbor.second, start, neighbor.first});
        }
        
        while (!pq.empty() && visited.size() < graph_.size()) {
            int weight = std::get<0>(pq.top());
            T u = std::get<1>(pq.top());
            T v = std::get<2>(pq.top());
            pq.pop();
            
            if (visited.find(v) != visited.end()) {
                continue;
            }
            
            visited.insert(v);
            mst.push_back({u, v, weight});
            
            for (const auto& neighbor : get_neighbors(v)) {
                if (visited.find(neighbor.first) == visited.end()) {
                    pq.push({neighbor.second, v, neighbor.first});
                }
            }
        }
        
        return mst;
    }
    
    std::vector<std::tuple<T, T, int>> kruskal_mst() const {
        std::vector<std::tuple<int, T, T>> edges;
        
        for (const auto& pair : graph_) {
            T u = pair.first;
            for (const auto& edge : pair.second) {
                T v = edge.first;
                int weight = edge.second;
                if (!directed_ || u < v) {
                    edges.push_back({weight, u, v});
                }
            }
        }
        
        std::sort(edges.begin(), edges.end());
        
        std::unordered_map<T, T> parent;
        std::unordered_map<T, int> rank;
        
        for (const auto& pair : graph_) {
            parent[pair.first] = pair.first;
            rank[pair.first] = 0;
        }
        
        auto find = [&](T x) -> T {
            if (parent[x] != x) {
                parent[x] = find(parent[x]);
            }
            return parent[x];
        };
        
        auto unite = [&](T x, T y) {
            T px = find(x);
            T py = find(y);
            if (px == py) return;
            
            if (rank[px] < rank[py]) {
                parent[px] = py;
            } else if (rank[px] > rank[py]) {
                parent[py] = px;
            } else {
                parent[py] = px;
                rank[px]++;
            }
        };
        
        std::vector<std::tuple<T, T, int>> mst;
        for (const auto& edge : edges) {
            int weight = std::get<0>(edge);
            T u = std::get<1>(edge);
            T v = std::get<2>(edge);
            
            if (find(u) != find(v)) {
                unite(u, v);
                mst.push_back({u, v, weight});
            }
        }
        
        return mst;
    }
    
    std::vector<std::pair<T, int>> get_neighbors(const T& vertex) const {
        auto it = graph_.find(vertex);
        return it != graph_.end() ? it->second : std::vector<std::pair<T, int>>();
    }
    
    size_t size() const {
        return graph_.size();
    }
    
    bool empty() const {
        return graph_.empty();
    }
}; 