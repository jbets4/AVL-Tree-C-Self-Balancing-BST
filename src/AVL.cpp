#include "AVL.h"
#include <cctype>
#include <algorithm>

// clean up mem.
AVL::~AVL() { destroy(root); }
void AVL::destroy(Node* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

// ---------- Checking Input ---------
bool AVL::isEightDigits(const std::string& s) {
    if (s.size() != 8) return false;
    for (char c : s) if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    return true;
}
bool AVL::isAlphaSpace(const std::string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!(std::isalpha(static_cast<unsigned char>(c)) || c==' ')) return false;
    }
    return true;
}

// ---------- height / balance ----------
int AVL::height(Node* n) { return n ? n->height : 0; }
int AVL::balance(Node* n) { return n ? height(n->left) - height(n->right) : 0; }
void AVL::fixHeight(Node* n) {
    if (!n) return;
    n->height = 1 + std::max(height(n->left), height(n->right));
}

// ---------- the rotations ----------
Node* AVL::rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    fixHeight(y);
    fixHeight(x);
    return x;
}
Node* AVL::leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    fixHeight(x);
    fixHeight(y);
    return y;
}

Node* AVL::rebalance(Node* node) {
    fixHeight(node);
    int bf = balance(node);
    if (bf > 1) { //left heavy
        if (balance(node->left) < 0) node->left = leftRotate(node->left); // LR
        return rightRotate(node); // LL
    }
    if (bf < -1) { //right heavy
        if (balance(node->right) > 0) node->right = rightRotate(node->right); // RL
        return leftRotate(node); // RR
    }
    return node;
}

// helpers
Node* AVL::minValueNode(Node* n) {
    Node* cur = n;
    while (cur && cur->left) cur = cur->left;
    return cur;
}

// ------ insert ------
bool AVL::insert(const std::string& name, const std::string& id) {
    if (!isEightDigits(id) || !isAlphaSpace(name)) return false;
    bool ok = true;
    root = insertNode(root, name, id, ok);
    return ok;
}
Node* AVL::insertNode(Node* node, const std::string& name, const std::string& id, bool& ok) {
    if (!node) return new Node(name, id);
    if (id == node->id) { ok = false; return node; } // dup id
    if (id < node->id) node->left = insertNode(node->left, name, id, ok);
    else               node->right = insertNode(node->right, name, id, ok);
    if (!ok) return node;
    return rebalance(node);
}

// ---------- remove ----------
bool AVL::remove(const std::string& id) {
    if (!isEightDigits(id)) return false;
    bool ok = false;
    root = removeNode(root, id, ok);
    return ok;
}
Node* AVL::removeNode(Node* node, const std::string& id, bool& ok) {
    if (!node) return nullptr;
    if (id < node->id) node->left = removeNode(node->left, id, ok);
    else if (id > node->id) node->right = removeNode(node->right, id, ok);
    else {
        ok = true;
        if (!node->left || !node->right) { // 0 or 1 child
            Node* child = node->left ? node->left : node->right;
            delete node;
            return child;
        } else { //2 children
            Node* succ = minValueNode(node->right); // inorder successor
            node->name = succ->name;
            node->id   = succ->id;
            node->right = removeNode(node->right, succ->id, ok);
        }
    }
    return rebalance(node);
}

// ---------- search ----------
Node* AVL::findById(Node* node, const std::string& id) {
    if (!node) return nullptr;
    if (id == node->id) return node;
    if (id < node->id) return findById(node->left, id);
    return findById(node->right, id);
}
bool AVL::searchId(const std::string& id, std::string& outName) const {
    Node* f = findById(root, id);
    if (!f) return false;
    outName = f->name;
    return true;
}
void AVL::preorderIdsByName(Node* node, const std::string& name, std::vector<std::string>& out) {
    if (!node) return;
    if (node->name == name) out.push_back(node->id);
    preorderIdsByName(node->left, name, out);
    preorderIdsByName(node->right, name, out);
}
void AVL::searchName(const std::string& name, std::vector<std::string>& outIds) const {
    outIds.clear();
    preorderIdsByName(root, name, outIds); // preorder-relative order
}

// ---------- traversals (names) ----------
void AVL::inorderNames(Node* node, std::vector<std::string>& out) {
    if (!node) return;
    inorderNames(node->left, out);
    out.push_back(node->name);
    inorderNames(node->right, out);
}
void AVL::preorderNames(Node* node, std::vector<std::string>& out) {
    if (!node) return;
    out.push_back(node->name);
    preorderNames(node->left, out);
    preorderNames(node->right, out);
}
void AVL::postorderNames(Node* node, std::vector<std::string>& out) {
    if (!node) return;
    postorderNames(node->left, out);
    postorderNames(node->right, out);
    out.push_back(node->name);
}

void AVL::printInorder(std::ostream& os) const {
    std::vector<std::string> v;
    inorderNames(root, v);
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i) os << ", ";
        os << v[i];
    }
    os << '\n';
}
void AVL::printPreorder(std::ostream& os) const {
    std::vector<std::string> v;
    preorderNames(root, v);
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i) os << ", ";
        os << v[i];
    }
    os << '\n';
}
void AVL::printPostorder(std::ostream& os) const {
    std::vector<std::string> v;
    postorderNames(root, v);
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i) os << ", ";
        os << v[i];
    }
    os << '\n';
}

// ---------- level count ----------
int AVL::levelCount() const {
    if (!root) return 0;
    return root->height; // height stores levels-in-nodes
}

// removeInorder N (0-based)
bool AVL::removeInorder(int n) {
    if (n < 0) return false;
    bool ok = false;
    root = removeInorderK(root, n, ok);
    return ok;
}
Node* AVL::removeInorderK(Node* node, int& k, bool& ok) {
    if (!node) return nullptr;
    node->left = removeInorderK(node->left, k, ok);
    if (ok) return rebalance(node);
    if (k == 0) {
        ok = true;
        // delete this node (BST delete w/ successor preference)
        if (!node->left || !node->right) {
            Node* child = node->left ? node->left : node->right;
            delete node;
            return child;
        } else {
            Node* succ = minValueNode(node->right);
            node->name = succ->name;
            node->id   = succ->id;
            node->right = removeNode(node->right, succ->id, ok); // ok already true
            return rebalance(node);
        }
    }
    --k;
    node->right = removeInorderK(node->right, k, ok);
    return rebalance(node);
}
