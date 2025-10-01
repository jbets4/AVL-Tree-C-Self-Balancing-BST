#ifndef AVL_H
#define AVL_H

#include <string>
#include <vector>
#include <ostream>

struct Node {
    std::string name;
    std::string id;
    int height = 1;
    Node* left = nullptr;
    Node* right = nullptr;
    explicit Node(const std::string& nm, const std::string& uid)
        : name(nm), id(uid) {}
};

class AVL {
public:
    AVL() : root(nullptr) {}
    ~AVL();

    // API used by main (no raw memory in client)
    bool insert(const std::string& name, const std::string& id);
    bool remove(const std::string& id);
    bool searchId(const std::string& id, std::string& outName) const;
    void searchName(const std::string& name, std::vector<std::string>& outIds) const;

    void printInorder(std::ostream& os) const;
    void printPreorder(std::ostream& os) const;
    void printPostorder(std::ostream& os) const;

    int levelCount() const;          // 0 if empty
    bool removeInorder(int n);       // 0-based

private:
    Node* root;

    // memory
    static void destroy(Node* n);

    // validation helpers (used by main too, but we keep copies here as well)
    static bool isEightDigits(const std::string& s);
    static bool isAlphaSpace(const std::string& s);

    // AVL helpers
    static int height(Node* n);
    static int balance(Node* n);
    static void fixHeight(Node* n);

    static Node* rightRotate(Node* y);
    static Node* leftRotate(Node* x);

    static Node* minValueNode(Node* n);

    // core ops
    static Node* insertNode(Node* node, const std::string& name, const std::string& id, bool& ok);
    static Node* removeNode(Node* node, const std::string& id, bool& ok);

    static Node* rebalance(Node* node);

    // search
    static Node* findById(Node* node, const std::string& id);
    static void preorderIdsByName(Node* node, const std::string& name, std::vector<std::string>& out);

    // traversals (names)
    static void inorderNames(Node* node, std::vector<std::string>& out);
    static void preorderNames(Node* node, std::vector<std::string>& out);
    static void postorderNames(Node* node, std::vector<std::string>& out);

    // kth-by-inorder removal (0-based)
    static Node* removeInorderK(Node* node, int& k, bool& ok);
};

#endif // AVL_H
