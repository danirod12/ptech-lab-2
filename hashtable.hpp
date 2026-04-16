#ifndef PTECH_2_HASHTABLE_HPP
#define PTECH_2_HASHTABLE_HPP
#include <vector>

/**
 * Template class representing a hash table
 *
 * This class provides methods to insert elements into the hash table and to search for elements based on a key.
 * The insert method adds elements to the appropriate bucket based on the hash of the key, while the search method
 * retrieves all elements that match the given key by looking in the corresponding bucket. The class also keeps track
 * of the number of collisions that occur during insertions.
 *
 * @tparam T Type of the data stored in the hash table
 * @tparam Map Type of the mapping function used to extract keys from elements
 * (should be callable with an element of type T)
 * @tparam HashFunc Type of the hash function used to compute hash values from keys
 * (should be callable with a key and return size_t)
 */
template<typename T, typename Map, typename HashFunc>
class HashTable {
    Map m;
    HashFunc hash_func;

    size_t num_buckets;
    std::vector<std::vector<T>> table;
    int collisions = 0;

public:
    /**
     * Constructor for HashTable
     *
     * This constructor initializes the mapping function, hash function, and the number of buckets in the hash table.
     * It also initializes the table as a vector of vectors (buckets) to store the elements. The number of buckets
     * is set to the provided size, or 1 if the provided size is zero or negative.
     *
     * @param size The number of buckets in the hash table (should be greater than 0)
     * @param m The mapping function used to extract keys from elements
     * @param hf The hash function used to compute hash values from keys
     */
    HashTable(const size_t size, Map m, HashFunc hf)
        : m(std::move(m))
        , hash_func(std::move(hf))
        , num_buckets(size > 0 ? size : 1)
        , table(num_buckets)
    {}

    /**
     * Inserts an element into the hash table
     *
     * This method takes a reference to an element of type T, extracts its key using the mapping function, computes
     * the hash value of the key using the hash function, and determines the appropriate bucket index. If the bucket
     * is not empty, it increments the collision count. Finally, it adds the element to the corresponding bucket.
     *
     * @param p The element to be inserted into the hash table
     */
    void insert(const T &p) {
        auto key = m(p);
        size_t idx = hash_func(key) % num_buckets;

        if (!table[idx].empty()) {
            collisions++;
        }
        table[idx].push_back(p);
    }

    /**
     * Retrieves the number of collisions that have occurred during insertions into the hash table
     *
     * @return The number of collisions that have occurred
     */
    int getCollisions() const {
        return collisions;
    }

    /**
     * Searches for elements in the hash table based on a key
     *
     * This method takes a key, computes its hash value using the hash function, and determines the appropriate bucket
     * index. It then iterates through the elements in the corresponding bucket and collects those that match the key
     * (as determined by the mapping function) into a results vector, which is returned to the caller.
     *
     * @tparam K Type of the key to search for (should be comparable to the result of the mapping function)
     * @param key The key to search for in the hash table
     * @return A vector containing all elements from the corresponding bucket for which m(element) == key
     */
    template<typename K>
    std::vector<T> search(const K &key) const {
        std::vector<T> results;
        size_t idx = hash_func(key) % num_buckets;

        for (const auto &p : table[idx]) {
            if (m(p) == key) {
                results.push_back(p);
            }
        }
        return results;
    }
};

#endif // PTECH_2_HASHTABLE_HPP
