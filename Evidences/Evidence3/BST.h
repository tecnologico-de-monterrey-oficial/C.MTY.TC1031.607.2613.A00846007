// Ian Armando Borde Escobar A00846007

#ifndef BST_H
#define BST_H

#include <cstddef>
#include <functional>

template <typename Key>
class BST {
private:
    struct Node {
        Key key;
        unsigned long long count;
        Node* left;
        Node* right;
        explicit Node(const Key& value) : key(value), count(1), left(nullptr), right(nullptr) {}
    };

    Node* root;
    std::size_t nodeCount;

    static void clear(Node* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

    static std::size_t heightOf(const Node* node) {
        if (!node) return 0;
        const std::size_t left = heightOf(node->left);
        const std::size_t right = heightOf(node->right);
        return 1 + (left > right ? left : right);
    }

    template <typename Visitor>
    static void inorderOf(const Node* node, Visitor& visitor) {
        if (!node) return;
        inorderOf(node->left, visitor);
        visitor(node->key, node->count);
        inorderOf(node->right, visitor);
    }

public:
    BST() : root(nullptr), nodeCount(0) {}
    ~BST() { clear(root); }
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    void insert(const Key& key) {
        Node** link = &root;
        while (*link) {
            if (key == (*link)->key) {
                ++(*link)->count;
                return;
            }
            link = key < (*link)->key ? &(*link)->left : &(*link)->right;
        }
        *link = new Node(key);
        ++nodeCount;
    }

    unsigned long long search(const Key& key, std::size_t& comparisons) const {
        comparisons = 0;
        const Node* current = root;
        while (current) {
            ++comparisons;
            if (key == current->key) return current->count;
            current = key < current->key ? current->left : current->right;
        }
        return 0;
    }

    std::size_t size() const { return nodeCount; }
    std::size_t height() const { return heightOf(root); }

    template <typename Visitor>
    void inorder(Visitor visitor) const { inorderOf(root, visitor); }
};

#endif
