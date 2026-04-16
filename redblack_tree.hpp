#ifndef PTECH_2_REDBLACK_TREE_HPP
#define PTECH_2_REDBLACK_TREE_HPP
#include <vector>

/**
 * Template struct representing a node in a red-black tree
 *
 * This struct contains the data of type T, pointers to the left and right child nodes, a pointer to the parent node,
 * and a boolean indicating the color of the node (true for red, false for black). The constructor initializes the
 * data and sets the child pointers to nullptr and color to red by default.
 *
 * @tparam T Type of the data stored in the node
 */
template<typename T>
struct RBNode {
    /**
     * Data stored in the node
     */
    T data;
    /**
     * Pointer to the left child node
     */
    RBNode *left = nullptr;
    /**
     * Pointer to the right child node
     */
    RBNode *right = nullptr;
    /**
     * Pointer to the parent node
     */
    RBNode *parent = nullptr;
    /**
     * Color of the node (true for red, false for black)
     */
    bool color = true;

    /**
     * Constructor for RBNode
     *
     * This constructor initializes the data member with the provided value, sets the child pointers to nullptr,
     * and initializes the color to red by default.
     *
     * @param d The data to be stored in the node
     */
    explicit RBNode(const T &d) : data(d) {
    }
};

/**
 * Template class representing a red-black tree
 *
 * This class provides methods to insert elements into the red-black tree and to search for elements based on a mapping
 * function and a key. The insert method adds elements to the tree while maintaining the properties of the red-black
 * tree, and the search method retrieves all elements that match the given key according to the mapping function.
 *
 * @tparam T Type of the data stored in the tree nodes
 */
template<typename T, typename Map>
class RedBlackTree {
    Map m;
    RBNode<T> *root = nullptr;

    void leftRotate(RBNode<T> *x) {
        RBNode<T> *y = x->right;
        x->right = y->left;
        if (y->left) y->left->parent = x;
        y->parent = x->parent;
        if (!x->parent) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void rightRotate(RBNode<T> *x) {
        RBNode<T> *y = x->left;
        x->left = y->right;
        if (y->right) y->right->parent = x;
        y->parent = x->parent;
        if (!x->parent) root = y;
        else if (x == x->parent->right) x->parent->right = y;
        else x->parent->left = y;
        y->right = x;
        x->parent = y;
    }

    void reorderTree(RBNode<T> *k) {
        while (k->parent && k->parent->color) {
            if (k->parent == k->parent->parent->right) {
                RBNode<T> *u = k->parent->parent->left;
                if (u && u->color) {
                    u->color = false;
                    k->parent->color = false;
                    k->parent->parent->color = true;
                    k = k->parent->parent;
                } else {
                    if (k == k->parent->left) {
                        k = k->parent;
                        rightRotate(k);
                    }
                    k->parent->color = false;
                    k->parent->parent->color = true;
                    leftRotate(k->parent->parent);
                }
            } else {
                RBNode<T> *u = k->parent->parent->right;
                if (u && u->color) {
                    u->color = false;
                    k->parent->color = false;
                    k->parent->parent->color = true;
                    k = k->parent->parent;
                } else {
                    if (k == k->parent->right) {
                        k = k->parent;
                        leftRotate(k);
                    }
                    k->parent->color = false;
                    k->parent->parent->color = true;
                    rightRotate(k->parent->parent);
                }
            }
        }
        if (root) {
            root->color = false;
        }
    }

    template<typename K>
    void searchRec(RBNode<T> *node, const K &key, std::vector<T> &results) const {
        if (!node) {
            return;
        }

        auto k = m(node->data);

        if (k < key) {
            searchRec(node->right, key, results);
        } else if (key < k) {
            searchRec(node->left, key, results);
        } else {
            results.push_back(node->data);
            searchRec(node->left, key, results);
            searchRec(node->right, key, results);
        }
    }
public:
    /**
     * Constructor for RedBlackTree
     *
     * This constructor initializes the mapping function used for searching in the tree.
     *
     * @param m The mapping function that will be used to search for elements in the tree
     */
    explicit RedBlackTree(Map m) : m(std::move(m)) {
    }

    /**
     * Inserts an element into the red-black tree
     *
     * This method takes a reference to an element of type T and inserts it into the red-black tree while maintaining
     * the properties of the tree.
     *
     * @param p The element to be inserted into the tree
     */
    void insert(const T &p) {
        auto *node = new RBNode<T>(p);
        RBNode<T> *y = nullptr;
        RBNode<T> *x = root;

        while (x) {
            y = x;
            if (m(p) < m(x->data)) {
                x = x->left;
            } else {
                x = x->right;
            }
        }

        node->parent = y;
        if (!y) {
            root = node;
        } else if (m(p) < m(y->data)) {
            y->left = node;
        } else {
            y->right = node;
        }

        reorderTree(node);
    }

    /**
     * Searches for elements in the red-black tree based on a key
     *
     * This method takes a key and returns a vector of all elements in the tree that match the key according to the
     * mapping function. It uses a recursive helper function to traverse the tree and collect matching elements.
     *
     * @tparam K Type of the key to search for (should be comparable to the result of the mapping function)
     * @param key The key to search for in the tree
     * @return A vector containing all elements from the tree for which m(element) == key
     */
    template<typename K>
    std::vector<T> search(const K &key) const {
        std::vector<T> results;
        searchRec(root, key, results);
        return results;
    }
};

#endif // PTECH_2_REDBLACK_TREE_HPP
