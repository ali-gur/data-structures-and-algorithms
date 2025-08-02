class TreeNode:
    def __init__(self, val=0):
        self.val = val
        self.left = None
        self.right = None


class BinaryTree:
    def __init__(self):
        self.root = None
    
    def insert(self, val):
        if not self.root:
            self.root = TreeNode(val)
            return
        
        queue = [self.root]
        while queue:
            node = queue.pop(0)
            if not node.left:
                node.left = TreeNode(val)
                return
            if not node.right:
                node.right = TreeNode(val)
                return
            queue.append(node.left)
            queue.append(node.right)
    
    def insert_bst(self, val):
        if not self.root:
            self.root = TreeNode(val)
            return
        
        def _insert(node, val):
            if val < node.val:
                if node.left:
                    _insert(node.left, val)
                else:
                    node.left = TreeNode(val)
            else:
                if node.right:
                    _insert(node.right, val)
                else:
                    node.right = TreeNode(val)
        
        _insert(self.root, val)
    
    def search(self, val):
        def _search(node, val):
            if not node:
                return None
            if node.val == val:
                return node
            if val < node.val:
                return _search(node.left, val)
            return _search(node.right, val)
        
        return _search(self.root, val)
    
    def inorder_traversal(self):
        result = []
        
        def _inorder(node):
            if node:
                _inorder(node.left)
                result.append(node.val)
                _inorder(node.right)
        
        _inorder(self.root)
        return result
    
    def preorder_traversal(self):
        result = []
        
        def _preorder(node):
            if node:
                result.append(node.val)
                _preorder(node.left)
                _preorder(node.right)
        
        _preorder(self.root)
        return result
    
    def postorder_traversal(self):
        result = []
        
        def _postorder(node):
            if node:
                _postorder(node.left)
                _postorder(node.right)
                result.append(node.val)
        
        _postorder(self.root)
        return result
    
    def level_order_traversal(self):
        if not self.root:
            return []
        
        result = []
        queue = [self.root]
        
        while queue:
            level = []
            level_size = len(queue)
            
            for _ in range(level_size):
                node = queue.pop(0)
                level.append(node.val)
                
                if node.left:
                    queue.append(node.left)
                if node.right:
                    queue.append(node.right)
            
            result.append(level)
        
        return result
    
    def height(self):
        def _height(node):
            if not node:
                return -1
            return 1 + max(_height(node.left), _height(node.right))
        
        return _height(self.root)
    
    def size(self):
        def _size(node):
            if not node:
                return 0
            return 1 + _size(node.left) + _size(node.right)
        
        return _size(self.root)
    
    def is_bst(self):
        def _is_bst(node, min_val=float('-inf'), max_val=float('inf')):
            if not node:
                return True
            
            if not (min_val < node.val < max_val):
                return False
            
            return (_is_bst(node.left, min_val, node.val) and 
                    _is_bst(node.right, node.val, max_val))
        
        return _is_bst(self.root)
    
    def delete(self, val):
        def _delete(node, val):
            if not node:
                return None
            
            if val < node.val:
                node.left = _delete(node.left, val)
            elif val > node.val:
                node.right = _delete(node.right, val)
            else:
                if not node.left:
                    return node.right
                if not node.right:
                    return node.left
                
                successor = self._find_min(node.right)
                node.val = successor.val
                node.right = _delete(node.right, successor.val)
            
            return node
        
        self.root = _delete(self.root, val)
    
    def _find_min(self, node):
        while node.left:
            node = node.left
        return node
    
    def _find_max(self, node):
        while node.right:
            node = node.right
        return node
    
    def __str__(self):
        if not self.root:
            return "Empty Tree"
        
        def _build_string(node, prefix="", is_left=True):
            if not node:
                return ""
            
            result = prefix + ("└── " if is_left else "┌── ") + str(node.val) + "\n"
            result += _build_string(node.left, prefix + ("    " if is_left else "│   "), True)
            result += _build_string(node.right, prefix + ("    " if is_left else "│   "), False)
            return result
        
        return _build_string(self.root) 