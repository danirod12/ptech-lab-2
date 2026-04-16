#ifndef PTECH_2_SEARCH_HPP
#define PTECH_2_SEARCH_HPP

#include <vector>

/**
 * Linear search function that searches for elements in a vector based on a mapping function and a key
 *
 * This function iterates through the input vector and applies the mapping function to each element.
 * If the result of the mapping function matches the provided key, the original element is added to the results vector.
 *
 * @tparam T Type of elements in the input vector
 * @tparam Map Type of the mapping function (should be callable with an element of type T)
 * @tparam K Type of the key to search for (should be comparable to the result of the mapping function)
 * @param arr Input vector to search through
 * @param m Mapping function that takes an element of type T and returns a value that can be compared to key
 * @param key Value to search for (compared against the result of the mapping function)
 * @return A vector containing all elements from arr for which m(element) == key
 */
template<typename T, typename Map, typename K>
std::vector<T> linearSearch(const std::vector<T> &arr, const Map &m, const K &key) {
    std::vector<T> results;
    for (const auto &p: arr) {
        if (m(p) == key) {
            results.push_back(p);
        }
    }
    return results;
}

#endif //PTECH_2_SEARCH_HPP
