class UnionFind:
    def __init__(self, size):
        self.parent = list(range(size))
        self.rank = [0] * size
        self.size = [1] * size
        self.count = size
    
    def find(self, x):
        if self.parent[x] != x:
            self.parent[x] = self.find(self.parent[x])
        return self.parent[x]
    
    def union(self, x, y):
        root_x = self.find(x)
        root_y = self.find(y)
        
        if root_x == root_y:
            return
        
        if self.rank[root_x] < self.rank[root_y]:
            root_x, root_y = root_y, root_x
        
        self.parent[root_y] = root_x
        self.size[root_x] += self.size[root_y]
        
        if self.rank[root_x] == self.rank[root_y]:
            self.rank[root_x] += 1
        
        self.count -= 1
    
    def connected(self, x, y):
        return self.find(x) == self.find(y)
    
    def get_size(self, x):
        return self.size[self.find(x)]
    
    def get_count(self):
        return self.count
    
    def get_components(self):
        components = {}
        for i in range(len(self.parent)):
            root = self.find(i)
            if root not in components:
                components[root] = []
            components[root].append(i)
        return components


class UnionFindWithPathCompression:
    def __init__(self, size):
        self.parent = list(range(size))
        self.count = size
    
    def find(self, x):
        if self.parent[x] != x:
            self.parent[x] = self.find(self.parent[x])
        return self.parent[x]
    
    def union(self, x, y):
        root_x = self.find(x)
        root_y = self.find(y)
        
        if root_x != root_y:
            self.parent[root_y] = root_x
            self.count -= 1
    
    def connected(self, x, y):
        return self.find(x) == self.find(y)
    
    def get_count(self):
        return self.count


class UnionFindWithRank:
    def __init__(self, size):
        self.parent = list(range(size))
        self.rank = [0] * size
        self.count = size
    
    def find(self, x):
        if self.parent[x] != x:
            self.parent[x] = self.find(self.parent[x])
        return self.parent[x]
    
    def union(self, x, y):
        root_x = self.find(x)
        root_y = self.find(y)
        
        if root_x == root_y:
            return
        
        if self.rank[root_x] < self.rank[root_y]:
            root_x, root_y = root_y, root_x
        
        self.parent[root_y] = root_x
        
        if self.rank[root_x] == self.rank[root_y]:
            self.rank[root_x] += 1
        
        self.count -= 1
    
    def connected(self, x, y):
        return self.find(x) == self.find(y)
    
    def get_count(self):
        return self.count


class UnionFindWithSize:
    def __init__(self, size):
        self.parent = list(range(size))
        self.size = [1] * size
        self.count = size
    
    def find(self, x):
        if self.parent[x] != x:
            self.parent[x] = self.find(self.parent[x])
        return self.parent[x]
    
    def union(self, x, y):
        root_x = self.find(x)
        root_y = self.find(y)
        
        if root_x == root_y:
            return
        
        if self.size[root_x] < self.size[root_y]:
            root_x, root_y = root_y, root_x
        
        self.parent[root_y] = root_x
        self.size[root_x] += self.size[root_y]
        self.count -= 1
    
    def connected(self, x, y):
        return self.find(x) == self.find(y)
    
    def get_size(self, x):
        return self.size[self.find(x)]
    
    def get_count(self):
        return self.count


class UnionFindWithLazyUnion:
    def __init__(self, size):
        self.parent = list(range(size))
        self.count = size
    
    def find(self, x):
        while self.parent[x] != x:
            x = self.parent[x]
        return x
    
    def union(self, x, y):
        root_x = self.find(x)
        root_y = self.find(y)
        
        if root_x != root_y:
            self.parent[root_y] = root_x
            self.count -= 1
    
    def connected(self, x, y):
        return self.find(x) == self.find(y)
    
    def get_count(self):
        return self.count


def kruskal_mst(edges, vertices):
    """
    Kruskal's algorithm using Union-Find
    """
    uf = UnionFind(vertices)
    mst = []
    
    # Sort edges by weight
    edges.sort(key=lambda x: x[2])
    
    for u, v, weight in edges:
        if not uf.connected(u, v):
            uf.union(u, v)
            mst.append((u, v, weight))
        
        if uf.get_count() == 1:
            break
    
    return mst


def connected_components(graph):
    """
    Find connected components using Union-Find
    """
    vertices = len(graph)
    uf = UnionFind(vertices)
    
    for u in range(vertices):
        for v in graph[u]:
            uf.union(u, v)
    
    return uf.get_components()


def cycle_detection(edges, vertices):
    """
    Detect cycle in undirected graph using Union-Find
    """
    uf = UnionFind(vertices)
    
    for u, v in edges:
        if uf.connected(u, v):
            return True
        uf.union(u, v)
    
    return False


def minimum_spanning_tree_kruskal(edges, vertices):
    """
    Kruskal's algorithm for minimum spanning tree
    """
    uf = UnionFind(vertices)
    mst = []
    total_weight = 0
    
    edges.sort(key=lambda x: x[2])
    
    for u, v, weight in edges:
        if not uf.connected(u, v):
            uf.union(u, v)
            mst.append((u, v, weight))
            total_weight += weight
        
        if uf.get_count() == 1:
            break
    
    return mst, total_weight 