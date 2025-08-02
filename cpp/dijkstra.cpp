#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <limits>
#include <stdexcept>

template<typename T>
class Dijkstra {
private:
    std::unordered_map<T, std::vector<std::pair<T, int>>> graph_;
    std::unordered_set<T> vertices_;
    
public:
    Dijkstra() = default;
    
    void add_edge(const T& u, const T& v, int weight) {
        graph_[u].push_back({v, weight});
        vertices_.insert(u);
        vertices_.insert(v);
    }
    
    std::unordered_map<T, int> shortest_path(const T& start, const T& end = T()) {
        std::unordered_map<T, int> distances;
        std::unordered_map<T, T> previous;
        std::priority_queue<std::pair<int, T>, 
                           std::vector<std::pair<int, T>>, 
                           std::greater<std::pair<int, T>>> pq;
        std::unordered_set<T> visited;
        
        if (vertices_.find(start) == vertices_.end()) {
            return distances;
        }
        
        for (const T& vertex : vertices_) {
            distances[vertex] = std::numeric_limits<int>::max();
            previous[vertex] = T();
        }
        distances[start] = 0;
        pq.push({0, start});
        
        while (!pq.empty()) {
            int current_distance = pq.top().first;
            T current_vertex = pq.top().second;
            pq.pop();
            
            if (visited.find(current_vertex) != visited.end()) {
                continue;
            }
            
            visited.insert(current_vertex);
            
            if (!end.empty() && current_vertex == end) {
                break;
            }
            
            for (const auto& neighbor : get_neighbors(current_vertex)) {
                T neighbor_vertex = neighbor.first;
                int weight = neighbor.second;
                
                if (visited.find(neighbor_vertex) == visited.end()) {
                    int new_distance = current_distance + weight;
                    if (new_distance < distances[neighbor_vertex]) {
                        distances[neighbor_vertex] = new_distance;
                        previous[neighbor_vertex] = current_vertex;
                        pq.push({new_distance, neighbor_vertex});
                    }
                }
            }
        }
        
        return distances;
    }
    
    std::vector<T> get_path(const T& start, const T& end, const std::unordered_map<T, T>& previous) {
        if (previous.find(end) == previous.end() && start != end) {
            return {};
        }
        
        std::vector<T> path;
        T current = end;
        
        while (!current.empty()) {
            path.push_back(current);
            auto it = previous.find(current);
            current = (it != previous.end()) ? it->second : T();
        }
        
        std::reverse(path.begin(), path.end());
        return path;
    }
    
    struct PathResult {
        int distance;
        std::vector<T> path;
    };
    
    PathResult shortest_path_with_path(const T& start, const T& end) {
        auto distances = shortest_path(start, end);
        auto path = get_path(start, end, std::unordered_map<T, T>());
        
        PathResult result;
        if (distances.find(end) != distances.end() && 
            distances[end] != std::numeric_limits<int>::max()) {
            result.distance = distances[end];
            result.path = path;
        } else {
            result.distance = -1;
            result.path = {};
        }
        
        return result;
    }
    
    std::unordered_map<T, PathResult> all_shortest_paths(const T& start) {
        auto distances = shortest_path(start);
        std::unordered_map<T, T> previous;
        
        // Reconstruct previous map
        std::priority_queue<std::pair<int, T>, 
                           std::vector<std::pair<int, T>>, 
                           std::greater<std::pair<int, T>>> pq;
        std::unordered_set<T> visited;
        
        for (const T& vertex : vertices_) {
            previous[vertex] = T();
        }
        
        pq.push({0, start});
        
        while (!pq.empty()) {
            int current_distance = pq.top().first;
            T current_vertex = pq.top().second;
            pq.pop();
            
            if (visited.find(current_vertex) != visited.end()) {
                continue;
            }
            
            visited.insert(current_vertex);
            
            for (const auto& neighbor : get_neighbors(current_vertex)) {
                T neighbor_vertex = neighbor.first;
                int weight = neighbor.second;
                
                if (visited.find(neighbor_vertex) == visited.end()) {
                    int new_distance = current_distance + weight;
                    if (new_distance < distances[neighbor_vertex]) {
                        distances[neighbor_vertex] = new_distance;
                        previous[neighbor_vertex] = current_vertex;
                        pq.push({new_distance, neighbor_vertex});
                    }
                }
            }
        }
        
        std::unordered_map<T, PathResult> result;
        for (const T& vertex : vertices_) {
            if (distances[vertex] != std::numeric_limits<int>::max()) {
                PathResult path_result;
                path_result.distance = distances[vertex];
                path_result.path = get_path(start, vertex, previous);
                result[vertex] = path_result;
            }
        }
        
        return result;
    }
    
    std::vector<std::pair<T, int>> get_neighbors(const T& vertex) const {
        auto it = graph_.find(vertex);
        return it != graph_.end() ? it->second : std::vector<std::pair<T, int>>();
    }
    
    std::vector<T> get_vertices() const {
        return std::vector<T>(vertices_.begin(), vertices_.end());
    }
    
    size_t size() const {
        return vertices_.size();
    }
    
    bool empty() const {
        return vertices_.empty();
    }
    
    void clear() {
        graph_.clear();
        vertices_.clear();
    }
};

template<typename T>
class DijkstraMatrix {
private:
    std::vector<std::vector<int>> graph_;
    size_t vertices_;
    
public:
    DijkstraMatrix(size_t vertices) : vertices_(vertices) {
        graph_.resize(vertices, std::vector<int>(vertices, std::numeric_limits<int>::max()));
        for (size_t i = 0; i < vertices; ++i) {
            graph_[i][i] = 0;
        }
    }
    
    void add_edge(size_t u, size_t v, int weight) {
        if (u < vertices_ && v < vertices_) {
            graph_[u][v] = weight;
        }
    }
    
    std::vector<int> shortest_path(size_t start) {
        std::vector<int> distances(vertices_, std::numeric_limits<int>::max());
        std::vector<bool> visited(vertices_, false);
        
        distances[start] = 0;
        
        for (size_t i = 0; i < vertices_; ++i) {
            int min_distance = std::numeric_limits<int>::max();
            size_t min_vertex = vertices_;
            
            for (size_t v = 0; v < vertices_; ++v) {
                if (!visited[v] && distances[v] < min_distance) {
                    min_distance = distances[v];
                    min_vertex = v;
                }
            }
            
            if (min_vertex == vertices_) {
                break;
            }
            
            visited[min_vertex] = true;
            
            for (size_t v = 0; v < vertices_; ++v) {
                if (!visited[v] && 
                    graph_[min_vertex][v] != std::numeric_limits<int>::max() &&
                    distances[min_vertex] + graph_[min_vertex][v] < distances[v]) {
                    distances[v] = distances[min_vertex] + graph_[min_vertex][v];
                }
            }
        }
        
        return distances;
    }
    
    size_t size() const {
        return vertices_;
    }
};

template<typename T>
class DijkstraWithPathReconstruction {
private:
    std::unordered_map<T, std::vector<std::pair<T, int>>> graph_;
    std::unordered_set<T> vertices_;
    
public:
    DijkstraWithPathReconstruction() = default;
    
    void add_edge(const T& u, const T& v, int weight) {
        graph_[u].push_back({v, weight});
        vertices_.insert(u);
        vertices_.insert(v);
    }
    
    struct PathResult {
        int distance;
        std::vector<T> path;
    };
    
    PathResult shortest_path(const T& start, const T& end) {
        if (vertices_.find(start) == vertices_.end() || 
            vertices_.find(end) == vertices_.end()) {
            return {-1, {}};
        }
        
        std::unordered_map<T, int> distances;
        std::unordered_map<T, T> previous;
        std::priority_queue<std::pair<int, T>, 
                           std::vector<std::pair<int, T>>, 
                           std::greater<std::pair<int, T>>> pq;
        std::unordered_set<T> visited;
        
        for (const T& vertex : vertices_) {
            distances[vertex] = std::numeric_limits<int>::max();
            previous[vertex] = T();
        }
        distances[start] = 0;
        pq.push({0, start});
        
        while (!pq.empty()) {
            int current_distance = pq.top().first;
            T current_vertex = pq.top().second;
            pq.pop();
            
            if (visited.find(current_vertex) != visited.end()) {
                continue;
            }
            
            visited.insert(current_vertex);
            
            if (current_vertex == end) {
                break;
            }
            
            for (const auto& neighbor : get_neighbors(current_vertex)) {
                T neighbor_vertex = neighbor.first;
                int weight = neighbor.second;
                
                if (visited.find(neighbor_vertex) == visited.end()) {
                    int new_distance = current_distance + weight;
                    if (new_distance < distances[neighbor_vertex]) {
                        distances[neighbor_vertex] = new_distance;
                        previous[neighbor_vertex] = current_vertex;
                        pq.push({new_distance, neighbor_vertex});
                    }
                }
            }
        }
        
        PathResult result;
        if (distances[end] == std::numeric_limits<int>::max()) {
            result.distance = -1;
            result.path = {};
        } else {
            result.distance = distances[end];
            result.path = reconstruct_path(start, end, previous);
        }
        
        return result;
    }
    
    std::unordered_map<T, PathResult> all_shortest_paths(const T& start) {
        if (vertices_.find(start) == vertices_.end()) {
            return {};
        }
        
        std::unordered_map<T, int> distances;
        std::unordered_map<T, T> previous;
        std::priority_queue<std::pair<int, T>, 
                           std::vector<std::pair<int, T>>, 
                           std::greater<std::pair<int, T>>> pq;
        std::unordered_set<T> visited;
        
        for (const T& vertex : vertices_) {
            distances[vertex] = std::numeric_limits<int>::max();
            previous[vertex] = T();
        }
        distances[start] = 0;
        pq.push({0, start});
        
        while (!pq.empty()) {
            int current_distance = pq.top().first;
            T current_vertex = pq.top().second;
            pq.pop();
            
            if (visited.find(current_vertex) != visited.end()) {
                continue;
            }
            
            visited.insert(current_vertex);
            
            for (const auto& neighbor : get_neighbors(current_vertex)) {
                T neighbor_vertex = neighbor.first;
                int weight = neighbor.second;
                
                if (visited.find(neighbor_vertex) == visited.end()) {
                    int new_distance = current_distance + weight;
                    if (new_distance < distances[neighbor_vertex]) {
                        distances[neighbor_vertex] = new_distance;
                        previous[neighbor_vertex] = current_vertex;
                        pq.push({new_distance, neighbor_vertex});
                    }
                }
            }
        }
        
        std::unordered_map<T, PathResult> result;
        for (const T& vertex : vertices_) {
            if (distances[vertex] != std::numeric_limits<int>::max()) {
                PathResult path_result;
                path_result.distance = distances[vertex];
                path_result.path = reconstruct_path(start, vertex, previous);
                result[vertex] = path_result;
            }
        }
        
        return result;
    }
    
    std::vector<std::pair<T, int>> get_neighbors(const T& vertex) const {
        auto it = graph_.find(vertex);
        return it != graph_.end() ? it->second : std::vector<std::pair<T, int>>();
    }
    
    size_t size() const {
        return vertices_.size();
    }
    
    bool empty() const {
        return vertices_.empty();
    }
    
private:
    std::vector<T> reconstruct_path(const T& start, const T& end, 
                                   const std::unordered_map<T, T>& previous) {
        std::vector<T> path;
        T current = end;
        
        while (!current.empty()) {
            path.push_back(current);
            auto it = previous.find(current);
            current = (it != previous.end()) ? it->second : T();
        }
        
        std::reverse(path.begin(), path.end());
        return path;
    }
};

template<typename T>
std::unordered_map<T, int> dijkstra_algorithm(const std::unordered_map<T, std::vector<std::pair<T, int>>>& graph, 
                                              const T& start) {
    std::unordered_map<T, int> distances;
    std::priority_queue<std::pair<int, T>, 
                       std::vector<std::pair<int, T>>, 
                       std::greater<std::pair<int, T>>> pq;
    std::unordered_set<T> visited;
    
    for (const auto& pair : graph) {
        distances[pair.first] = std::numeric_limits<int>::max();
    }
    distances[start] = 0;
    pq.push({0, start});
    
    while (!pq.empty()) {
        int current_distance = pq.top().first;
        T current_vertex = pq.top().second;
        pq.pop();
        
        if (visited.find(current_vertex) != visited.end()) {
            continue;
        }
        
        visited.insert(current_vertex);
        
        for (const auto& neighbor : graph.at(current_vertex)) {
            T neighbor_vertex = neighbor.first;
            int weight = neighbor.second;
            
            if (visited.find(neighbor_vertex) == visited.end()) {
                int new_distance = current_distance + weight;
                if (new_distance < distances[neighbor_vertex]) {
                    distances[neighbor_vertex] = new_distance;
                    pq.push({new_distance, neighbor_vertex});
                }
            }
        }
    }
    
    return distances;
} 