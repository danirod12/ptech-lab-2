#ifndef PTECH_2_BINARY_TREE_HPP
#define PTECH_2_BINARY_TREE_HPP
#include <vector>

/**
 * Template struct representing a node in a binary search tree (BST)
 *
 * This struct contains the data of type T, and pointers to the left and right child nodes.
 * The constructor initializes the data and sets the child pointers to nullptr.
 *
 * @tparam T Type of the data stored in the node
 */
template<typename T>
struct BSTNode {
    /**
     * Data stored in the node
     */
    T data;
    /**
     * Pointer to the left child node
     */
    BSTNode *left = nullptr;
    /**
     * Pointer to the right child node
     */
    BSTNode *right = nullptr;

    /**
     * Constructor for BSTNode
     *
     * This constructor initializes the data member with the provided value and
     * sets the left and right child pointers to nullptr.
     *
     * @param d The data to be stored in the node
     */
    explicit BSTNode(const T &d) : data(d) {
    }
};

/**
 * Template class representing a binary search tree (BST)
 *
 * This class provides methods to insert elements into the BST and to search for elements based on a mapping
 * function and a key. The insert method adds elements to the tree while maintaining the BST property, and
 * the search method retrieves all elements that match the given key according to the mapping function.
 *
 * @tparam T Type of the data stored in the tree nodes
 */
template<typename T, typename Map>
class BinarySearchTree {
    Map m;
    BSTNode<T> *root = nullptr;

public:
    /**
     * Constructor for BinarySearchTree
     *
     * This constructor initializes the mapping function used for searching in the tree.
     *
     * @param m The mapping function that will be used to search for elements in the tree
     */
    explicit BinarySearchTree(Map m) : m(std::move(m)) {
    }

    /**
     * Inserts an element into the binary search tree
     *
     * This method takes a reference to an element of type T and inserts it into the BST while maintaining the
     * properties of the tree.
     *
     * @param p The element to be inserted into the tree
     */
    void insert(const T &p) {
        root = insertRec(root, p);
    }

    /**
     * Searches for elements in the binary search tree based on a mapping function and a key
     *
     * This method takes a mapping function and a key, and returns a vector of all elements in the BST for
     * which the mapping function returns a value equal to the key. The search is performed recursively
     * starting from the root of the tree.
     *
     * @tparam K Type of the key to search for (should be comparable to the result of the mapping function)
     * @param key Value to search for (compared against the result of the mapping function)
     * @return A vector containing all elements from the BST for which m(element) == key
     */
    template<typename K>
    std::vector<T> search(const K &key) const {
        std::vector<T> results;
        searchRec(root, key, results);
        return results;
    }

private:
    BSTNode<T> *insertRec(BSTNode<T> *node, const T &p) {
        if (node == nullptr) {
            return new BSTNode(p);
        }
        if (m(p) < m(node->data)) {
            node->left = insertRec(node->left, p);
        } else {
            node->right = insertRec(node->right, p);
        }
        return node;
    }

    template<typename K>
    void searchRec(BSTNode<T> *node, const K &key, std::vector<T> &results) const {
        if (node == nullptr) return;
        if (m(node->data) < key) {
            searchRec(node->right, key, results);
        } else if (m(node->data) > key) {
            searchRec(node->left, key, results);
        } else {
            results.push_back(node->data);
            searchRec(node->left, key, results);
            searchRec(node->right, key, results);
        }
    }
};

#endif //PTECH_2_BINARY_TREE_HPP
