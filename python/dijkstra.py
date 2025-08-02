import heapq
from collections import defaultdict


class Dijkstra:
    def __init__(self, graph=None):
        self.graph = graph if graph else defaultdict(list)
        self.vertices = set()
    
    def add_edge(self, u, v, weight):
        self.graph[u].append((v, weight))
        self.vertices.add(u)
        self.vertices.add(v)
    
    def shortest_path(self, start, end=None):
        if start not in self.vertices:
            return {}
        
        distances = {vertex: float('inf') for vertex in self.vertices}
        distances[start] = 0
        previous = {vertex: None for vertex in self.vertices}
        
        pq = [(0, start)]
        visited = set()
        
        while pq:
            current_distance, current_vertex = heapq.heappop(pq)
            
            if current_vertex in visited:
                continue
            
            visited.add(current_vertex)
            
            if end and current_vertex == end:
                break
            
            for neighbor, weight in self.graph[current_vertex]:
                distance = current_distance + weight
                
                if distance < distances[neighbor]:
                    distances[neighbor] = distance
                    previous[neighbor] = current_vertex
                    heapq.heappush(pq, (distance, neighbor))
        
        return distances, previous
    
    def get_path(self, start, end, previous):
        if previous[end] is None and start != end:
            return []
        
        path = []
        current = end
        
        while current is not None:
            path.append(current)
            current = previous[current]
        
        path.reverse()
        return path
    
    def shortest_path_with_path(self, start, end):
        distances, previous = self.shortest_path(start, end)
        path = self.get_path(start, end, previous)
        
        return {
            'distance': distances[end] if distances[end] != float('inf') else None,
            'path': path if distances[end] != float('inf') else []
        }
    
    def all_shortest_paths(self, start):
        distances, previous = self.shortest_path(start)
        
        result = {}
        for vertex in self.vertices:
            if distances[vertex] != float('inf'):
                path = self.get_path(start, vertex, previous)
                result[vertex] = {
                    'distance': distances[vertex],
                    'path': path
                }
        
        return result


class DijkstraMatrix:
    def __init__(self, vertices):
        self.vertices = vertices
        self.graph = [[float('inf')] * vertices for _ in range(vertices)]
        
        for i in range(vertices):
            self.graph[i][i] = 0
    
    def add_edge(self, u, v, weight):
        self.graph[u][v] = weight
    
    def shortest_path(self, start):
        distances = [float('inf')] * self.vertices
        distances[start] = 0
        visited = [False] * self.vertices
        
        for _ in range(self.vertices):
            min_distance = float('inf')
            min_vertex = -1
            
            for v in range(self.vertices):
                if not visited[v] and distances[v] < min_distance:
                    min_distance = distances[v]
                    min_vertex = v
            
            if min_vertex == -1:
                break
            
            visited[min_vertex] = True
            
            for v in range(self.vertices):
                if (not visited[v] and 
                    self.graph[min_vertex][v] != float('inf') and
                    distances[min_vertex] + self.graph[min_vertex][v] < distances[v]):
                    distances[v] = distances[min_vertex] + self.graph[min_vertex][v]
        
        return distances


class DijkstraWithPathReconstruction:
    def __init__(self):
        self.graph = defaultdict(list)
        self.vertices = set()
    
    def add_edge(self, u, v, weight):
        self.graph[u].append((v, weight))
        self.vertices.add(u)
        self.vertices.add(v)
    
    def shortest_path(self, start, end):
        if start not in self.vertices or end not in self.vertices:
            return None
        
        distances = {vertex: float('inf') for vertex in self.vertices}
        distances[start] = 0
        previous = {vertex: None for vertex in self.vertices}
        
        pq = [(0, start)]
        visited = set()
        
        while pq:
            current_distance, current_vertex = heapq.heappop(pq)
            
            if current_vertex in visited:
                continue
            
            visited.add(current_vertex)
            
            if current_vertex == end:
                break
            
            for neighbor, weight in self.graph[current_vertex]:
                distance = current_distance + weight
                
                if distance < distances[neighbor]:
                    distances[neighbor] = distance
                    previous[neighbor] = current_vertex
                    heapq.heappush(pq, (distance, neighbor))
        
        if distances[end] == float('inf'):
            return None
        
        path = []
        current = end
        while current is not None:
            path.append(current)
            current = previous[current]
        path.reverse()
        
        return {
            'distance': distances[end],
            'path': path
        }
    
    def all_shortest_paths(self, start):
        if start not in self.vertices:
            return {}
        
        distances = {vertex: float('inf') for vertex in self.vertices}
        distances[start] = 0
        previous = {vertex: None for vertex in self.vertices}
        
        pq = [(0, start)]
        visited = set()
        
        while pq:
            current_distance, current_vertex = heapq.heappop(pq)
            
            if current_vertex in visited:
                continue
            
            visited.add(current_vertex)
            
            for neighbor, weight in self.graph[current_vertex]:
                distance = current_distance + weight
                
                if distance < distances[neighbor]:
                    distances[neighbor] = distance
                    previous[neighbor] = current_vertex
                    heapq.heappush(pq, (distance, neighbor))
        
        result = {}
        for vertex in self.vertices:
            if distances[vertex] != float('inf'):
                path = []
                current = vertex
                while current is not None:
                    path.append(current)
                    current = previous[current]
                path.reverse()
                
                result[vertex] = {
                    'distance': distances[vertex],
                    'path': path
                }
        
        return result


def dijkstra_algorithm(graph, start):
    """
    Simple Dijkstra implementation for adjacency list representation
    """
    distances = {vertex: float('inf') for vertex in graph}
    distances[start] = 0
    pq = [(0, start)]
    visited = set()
    
    while pq:
        current_distance, current_vertex = heapq.heappop(pq)
        
        if current_vertex in visited:
            continue
        
        visited.add(current_vertex)
        
        for neighbor, weight in graph[current_vertex]:
            distance = current_distance + weight
            
            if distance < distances[neighbor]:
                distances[neighbor] = distance
                heapq.heappush(pq, (distance, neighbor))
    
    return distances 