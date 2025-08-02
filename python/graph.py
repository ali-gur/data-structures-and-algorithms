from collections import defaultdict, deque
import heapq


class Graph:
    def __init__(self, directed=False):
        self.graph = defaultdict(list)
        self.directed = directed
        self.vertices = set()
    
    def add_edge(self, u, v, weight=1):
        self.graph[u].append((v, weight))
        self.vertices.add(u)
        self.vertices.add(v)
        
        if not self.directed:
            self.graph[v].append((u, weight))
    
    def remove_edge(self, u, v):
        if u in self.graph:
            self.graph[u] = [(vertex, weight) for vertex, weight in self.graph[u] if vertex != v]
        
        if not self.directed and v in self.graph:
            self.graph[v] = [(vertex, weight) for vertex, weight in self.graph[v] if vertex != u]
    
    def get_neighbors(self, vertex):
        return self.graph[vertex]
    
    def get_vertices(self):
        return list(self.vertices)
    
    def get_edges(self):
        edges = []
        for vertex in self.graph:
            for neighbor, weight in self.graph[vertex]:
                if self.directed or vertex < neighbor:
                    edges.append((vertex, neighbor, weight))
        return edges
    
    def bfs(self, start):
        if start not in self.vertices:
            return []
        
        visited = set()
        queue = deque([start])
        visited.add(start)
        result = []
        
        while queue:
            vertex = queue.popleft()
            result.append(vertex)
            
            for neighbor, _ in self.graph[vertex]:
                if neighbor not in visited:
                    visited.add(neighbor)
                    queue.append(neighbor)
        
        return result
    
    def dfs(self, start):
        if start not in self.vertices:
            return []
        
        visited = set()
        result = []
        
        def _dfs(vertex):
            visited.add(vertex)
            result.append(vertex)
            
            for neighbor, _ in self.graph[vertex]:
                if neighbor not in visited:
                    _dfs(neighbor)
        
        _dfs(start)
        return result
    
    def topological_sort(self):
        if not self.directed:
            raise ValueError("Topological sort requires a directed graph")
        
        in_degree = defaultdict(int)
        for vertex in self.vertices:
            for neighbor, _ in self.graph[vertex]:
                in_degree[neighbor] += 1
        
        queue = deque([vertex for vertex in self.vertices if in_degree[vertex] == 0])
        result = []
        
        while queue:
            vertex = queue.popleft()
            result.append(vertex)
            
            for neighbor, _ in self.graph[vertex]:
                in_degree[neighbor] -= 1
                if in_degree[neighbor] == 0:
                    queue.append(neighbor)
        
        if len(result) != len(self.vertices):
            raise ValueError("Graph contains a cycle")
        
        return result
    
    def has_cycle(self):
        if not self.directed:
            return self._has_cycle_undirected()
        return self._has_cycle_directed()
    
    def _has_cycle_directed(self):
        visited = set()
        rec_stack = set()
        
        def _dfs(vertex):
            visited.add(vertex)
            rec_stack.add(vertex)
            
            for neighbor, _ in self.graph[vertex]:
                if neighbor not in visited:
                    if _dfs(neighbor):
                        return True
                elif neighbor in rec_stack:
                    return True
            
            rec_stack.remove(vertex)
            return False
        
        for vertex in self.vertices:
            if vertex not in visited:
                if _dfs(vertex):
                    return True
        return False
    
    def _has_cycle_undirected(self):
        visited = set()
        
        def _dfs(vertex, parent):
            visited.add(vertex)
            
            for neighbor, _ in self.graph[vertex]:
                if neighbor not in visited:
                    if _dfs(neighbor, vertex):
                        return True
                elif neighbor != parent:
                    return True
            return False
        
        for vertex in self.vertices:
            if vertex not in visited:
                if _dfs(vertex, None):
                    return True
        return False
    
    def is_connected(self):
        if not self.vertices:
            return True
        
        start = next(iter(self.vertices))
        visited = set()
        
        def _dfs(vertex):
            visited.add(vertex)
            for neighbor, _ in self.graph[vertex]:
                if neighbor not in visited:
                    _dfs(neighbor)
        
        _dfs(start)
        return len(visited) == len(self.vertices)
    
    def __str__(self):
        result = []
        for vertex in sorted(self.vertices):
            neighbors = [f"{neighbor}({weight})" for neighbor, weight in self.graph[vertex]]
            result.append(f"{vertex}: {', '.join(neighbors)}")
        return "\n".join(result)


class WeightedGraph:
    def __init__(self, directed=False):
        self.graph = defaultdict(list)
        self.directed = directed
        self.vertices = set()
    
    def add_edge(self, u, v, weight):
        self.graph[u].append((v, weight))
        self.vertices.add(u)
        self.vertices.add(v)
        
        if not self.directed:
            self.graph[v].append((u, weight))
    
    def dijkstra(self, start):
        if start not in self.vertices:
            return {}
        
        distances = {vertex: float('inf') for vertex in self.vertices}
        distances[start] = 0
        pq = [(0, start)]
        visited = set()
        
        while pq:
            dist, vertex = heapq.heappop(pq)
            
            if vertex in visited:
                continue
            
            visited.add(vertex)
            
            for neighbor, weight in self.graph[vertex]:
                if neighbor not in visited:
                    new_dist = dist + weight
                    if new_dist < distances[neighbor]:
                        distances[neighbor] = new_dist
                        heapq.heappush(pq, (new_dist, neighbor))
        
        return distances
    
    def bellman_ford(self, start):
        if start not in self.vertices:
            return {}
        
        distances = {vertex: float('inf') for vertex in self.vertices}
        distances[start] = 0
        
        for _ in range(len(self.vertices) - 1):
            for u in self.vertices:
                for v, weight in self.graph[u]:
                    if distances[u] != float('inf') and distances[u] + weight < distances[v]:
                        distances[v] = distances[u] + weight
        
        # Check for negative cycles
        for u in self.vertices:
            for v, weight in self.graph[u]:
                if distances[u] != float('inf') and distances[u] + weight < distances[v]:
                    raise ValueError("Graph contains negative cycle")
        
        return distances
    
    def prim_mst(self):
        if not self.vertices:
            return []
        
        start = next(iter(self.vertices))
        visited = {start}
        edges = []
        pq = [(weight, start, neighbor) for neighbor, weight in self.graph[start]]
        heapq.heapify(pq)
        
        while pq and len(visited) < len(self.vertices):
            weight, u, v = heapq.heappop(pq)
            
            if v in visited:
                continue
            
            visited.add(v)
            edges.append((u, v, weight))
            
            for neighbor, weight in self.graph[v]:
                if neighbor not in visited:
                    heapq.heappush(pq, (weight, v, neighbor))
        
        return edges
    
    def kruskal_mst(self):
        edges = []
        for u in self.vertices:
            for v, weight in self.graph[u]:
                if not self.directed or u < v:
                    edges.append((weight, u, v))
        
        edges.sort()
        
        parent = {vertex: vertex for vertex in self.vertices}
        
        def find(vertex):
            if parent[vertex] != vertex:
                parent[vertex] = find(parent[vertex])
            return parent[vertex]
        
        def union(u, v):
            parent[find(u)] = find(v)
        
        mst = []
        for weight, u, v in edges:
            if find(u) != find(v):
                union(u, v)
                mst.append((u, v, weight))
        
        return mst 