#include <iostream>
#include <map>
#include <vector>

#include "binary_tree.hpp"
#include "hashtable.hpp"
#include "misc.hpp"
#include "redblack_tree.hpp"
#include "search.hpp"
#include "taxpayer.hpp"

int main() {
    std::vector<int> sizes = {
        100, 500, 1000, 5000, 15000, 50000, 100000, 150000, 250000, 500000, 750000, 1000000
    };

    std::ofstream results("search_times.csv");
    results << "Size,Linear,HashTable,BST,RedBlack,Multimap\n";

    std::ofstream coll("collisions.csv");
    coll << "Size,Collisions\n";

    auto stringhash = [](const std::string& s) -> size_t {
        size_t hash = 0;
        for (char c : s) {
            hash = hash * 31 + static_cast<unsigned char>(c);
        }
        return hash;
    };

    std::string search_example = "Иванов Иван3 Иванович";
    for (const int n : sizes) {
        std::string input_file = "./data/data_" + std::to_string(n) + ".csv";
        std::vector<Taxpayer> original = readData(input_file);

        auto mapper = [](const Taxpayer& p) { return p.fio; };

        double d0 = measure_func([&](){ linearSearch(original, mapper, search_example); });

        int buckets = n * 2;
        if (n % 2 == 0) {
            ++buckets;
        }

        HashTable<Taxpayer, decltype(mapper), decltype(stringhash)> ht(buckets, mapper, stringhash);
        for (auto taxpayer : original) {
            ht.insert(taxpayer);
        }
        double d1 = measure_func([&](){ ht.search(search_example); });

        coll << n << "," << ht.getCollisions() << "\n";

        BinarySearchTree<Taxpayer, decltype(mapper)> bst(mapper);
        for (auto taxpayer : original) {
            bst.insert(taxpayer);
        }
        double d2 = measure_func([&](){ bst.search(search_example); });

        RedBlackTree<Taxpayer, decltype(mapper)> rbt(mapper);
        for (auto taxpayer : original) {
            rbt.insert(taxpayer);
        }
        double d3 = measure_func([&](){ rbt.search(search_example); });

        std::multimap<std::string, Taxpayer> mmap;
        for (const auto& taxpayer : original) {
            mmap.emplace(mapper(taxpayer), taxpayer);
        }
        double d4 = measure_func([&](){ mmap.equal_range(search_example); });

        results << n << "," << d0 << "," << d1 << "," << d2 << "," << d3 << "," << d4 << "\n";
        std::cout << "done for size " << n << std::endl;
    }
    std::cout << "done";
}
