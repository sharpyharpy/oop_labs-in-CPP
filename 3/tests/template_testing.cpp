#define CATCH_CONFIG_MAIN
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_all.hpp>
#include <string>
#include <vector>
#include <algorithm>
#include "CustomTable.hpp"

using namespace std;

TEST_CASE("CustomTable basic operations") {
    SECTION("Default constructor") {
        CustomTable<int> table;
        REQUIRE(table.empty());
        REQUIRE(table.size() == 0);
        REQUIRE(table.max_size() > 0);
    }

    SECTION("Constructor with bucket count") {
        CustomTable<int> table(16);
        REQUIRE(table.empty());
    }

    SECTION("Constructor with hash function") {
        auto hash = [](int x) { return x * 31; };
        CustomTable<int, decltype(hash)> table(8, hash);
        REQUIRE(table.empty());
    }

    SECTION("Copy constructor") {
        CustomTable<int> table1;
        table1.insert(1);
        table1.insert(2);
        table1.insert(3);
        
        CustomTable<int> table2(table1);
        REQUIRE(table2.size() == 3);
        REQUIRE(table2.contains(1));
        REQUIRE(table2.contains(2));
        REQUIRE(table2.contains(3));
    }

    SECTION("Move constructor") {
        CustomTable<int> table1;
        table1.insert(1);
        table1.insert(2);
        
        CustomTable<int> table2(std::move(table1));
        REQUIRE(table2.size() == 2);
        REQUIRE(table1.empty());
    }

    SECTION("Copy assignment") {
        CustomTable<int> table1;
        table1.insert(1);
        table1.insert(2);
        
        CustomTable<int> table2;
        table2 = table1;
        REQUIRE(table2.size() == 2);
        REQUIRE(table2.contains(1));
        REQUIRE(table2.contains(2));
    }

    SECTION("Move assignment") {
        CustomTable<int> table1;
        table1.insert(1);
        table1.insert(2);
        
        CustomTable<int> table2;
        table2 = std::move(table1);
        REQUIRE(table2.size() == 2);
        REQUIRE(table1.empty());
    }
}

TEST_CASE("CustomTable insertion operations") {
    SECTION("Insert single value") {
        CustomTable<int> table;
        auto result = table.insert(42);
        REQUIRE(table.size() == 1);
        REQUIRE(*result == 42);
        REQUIRE(table.contains(42));
    }

    SECTION("Insert duplicate value") {
        CustomTable<int> table;
        table.insert(42);
        table.insert(42);
        REQUIRE(table.size() == 2);
    }

    SECTION("Insert multiple values") {
        CustomTable<int> table;
        for (int i = 0; i < 10; ++i) {
            table.insert(i);
        }
        REQUIRE(table.size() == 10);
        for (int i = 0; i < 10; ++i) {
            REQUIRE(table.contains(i));
        }
    }

    SECTION("Insert with initializer list") {
        CustomTable<int> table;
        table.insert({1, 2, 3, 4, 5});
        REQUIRE(table.size() == 5);
        for (int i = 1; i <= 5; ++i) {
            REQUIRE(table.contains(i));
        }
    }

    SECTION("Insert with iterator range") {
        vector<int> vec = {1, 2, 3, 4, 5};
        CustomTable<int> table;
        table.insert(vec.begin(), vec.end());
        REQUIRE(table.size() == 5);
    }

    SECTION("Emplace value") {
        CustomTable<string> table;
        table.emplace("test");
        REQUIRE(table.size() == 1);
        REQUIRE(table.contains("test"));
    }

    SECTION("Insert with rehash") {
        CustomTable<int> table;
        table.max_load_factor(0.1f);
        
        for (int i = 0; i < 20; ++i) {
            table.insert(i);
        }
        
        REQUIRE(table.size() == 20);
        for (int i = 0; i < 20; ++i) {
            REQUIRE(table.contains(i));
        }
    }
}

TEST_CASE("CustomTable lookup operations") {
    SECTION("Find existing element") {
        CustomTable<int> table;
        table.insert(42);
        table.insert(99);
        
        auto it = table.find(42);
        REQUIRE(it != table.end());
        REQUIRE(*it == 42);
    }

    SECTION("Find non-existing element") {
        CustomTable<int> table;
        table.insert(42);
        
        auto it = table.find(99);
        REQUIRE(it == table.end());
    }

    SECTION("Const find") {
        CustomTable<int> table;
        table.insert(42);
        
        const CustomTable<int>& const_table = table;
        auto it = const_table.find(42);
        REQUIRE(it != const_table.end());
        REQUIRE(*it == 42);
    }

    SECTION("Count elements") {
        CustomTable<int> table;
        table.insert(42);
        table.insert(42);
        table.insert(99);
        
        REQUIRE(table.count(42) == 1);
        REQUIRE(table.count(99) == 1);
        REQUIRE(table.count(100) == 0);
    }

    SECTION("Contains check") {
        CustomTable<int> table;
        table.insert(42);
        
        REQUIRE(table.contains(42));
        REQUIRE_FALSE(table.contains(99));
    }
}

TEST_CASE("CustomTable erase operations") {
    SECTION("Erase by iterator") {
        CustomTable<int> table;
        table.insert(1);
        table.insert(2);
        table.insert(3);
        
        auto it = table.find(2);
        REQUIRE(it != table.end());
        
        it = table.erase(it);
        REQUIRE(table.size() == 2);
        REQUIRE_FALSE(table.contains(2));
        
        if (it != table.end()) {
            REQUIRE((*it == 1 || *it == 3));
        }
    }

    SECTION("Erase by key") {
        CustomTable<int> table;
        table.insert(1);
        table.insert(2);
        table.insert(3);
        
        REQUIRE(table.erase(2) == 1);
        REQUIRE(table.size() == 2);
        REQUIRE_FALSE(table.contains(2));
        
        REQUIRE(table.erase(99) == 0);
        REQUIRE(table.size() == 2);
    }

    SECTION("Clear table") {
        CustomTable<int> table;
        for (int i = 0; i < 10; ++i) {
            table.insert(i);
        }
        
        REQUIRE(table.size() == 10);
        table.clear();
        REQUIRE(table.empty());
        REQUIRE(table.size() == 0);
    }
}

TEST_CASE("CustomTable iterator operations") {
    SECTION("Begin and end iterators") {
        CustomTable<int> table;
        REQUIRE(table.begin() == table.end());
        
        table.insert(42);
        REQUIRE(table.begin() != table.end());
        REQUIRE(*table.begin() == 42);
    }

    SECTION("Const iterators") {
        CustomTable<int> table;
        table.insert(42);
        
        const CustomTable<int>& const_table = table;
        REQUIRE(const_table.begin() != const_table.end());
        REQUIRE(*const_table.begin() == 42);
        REQUIRE(const_table.cbegin() != const_table.cend());
    }

    SECTION("Iterator traversal") {
        CustomTable<int> table;
        vector<int> values = {1, 2, 3, 4, 5};
        
        for (int val : values) {
            table.insert(val);
        }
        
        vector<int> collected;
        for (auto it = table.begin(); it != table.end(); ++it) {
            collected.push_back(*it);
        }
        
        REQUIRE(collected.size() == values.size());
        sort(collected.begin(), collected.end());
        sort(values.begin(), values.end());
        REQUIRE(collected == values);
    }

    SECTION("Bidirectional iteration") {
        CustomTable<int> table;
        table.insert(1);
        table.insert(2);
        table.insert(3);
        
        auto it = table.begin();
        ++it;
        auto val1 = *it;
        --it;
        REQUIRE(*it == 1);
        ++it;
        REQUIRE(*it == val1);
        
        it = table.end();
        --it;
        REQUIRE((*it == 1 || *it == 2 || *it == 3));
    }

    SECTION("Iterator equality") {
        CustomTable<int> table;
        table.insert(1);
        table.insert(2);
        
        auto it1 = table.begin();
        auto it2 = table.begin();
        REQUIRE(it1 == it2);
        
        ++it1;
        REQUIRE(it1 != it2);
    }

    SECTION("Advance iterator") {
        CustomTable<int> table;
        for (int i = 0; i < 10; ++i) {
            table.insert(i);
        }
        
        auto it = table.begin();
        auto advanced = table.advance(it, 5);
        
        int count = 0;
        while (it != advanced) {
            ++it;
            ++count;
        }
        REQUIRE(count == 5);
    }
}

TEST_CASE("CustomTable hash and comparison") {
    SECTION("Hash function access") {
        CustomTable<int> table;
        auto hash_func = table.hash_function();
        REQUIRE(hash_func(42) == std::hash<int>{}(42));
    }

    SECTION("Key equality function") {
        CustomTable<int> table;
        auto equal_func = table.key_eq();
        REQUIRE(equal_func(42, 42));
        REQUIRE_FALSE(equal_func(42, 43));
    }

    SECTION("Custom hash function") {
        auto custom_hash = [](int x) { return x % 10; };
        CustomTable<int, decltype(custom_hash)> table(8, custom_hash);
        
        table.insert(42);
        table.insert(52);
        
        REQUIRE(table.contains(42));
        REQUIRE(table.contains(52));
    }
}

TEST_CASE("CustomTable load factor and rehash") {
    SECTION("Load factor calculation") {
        CustomTable<int> table;
        REQUIRE(table.load_factor() == 0.0f);
        
        table.insert(1);
        table.insert(2);
        table.insert(3);
        
        REQUIRE(table.load_factor() > 0.0f);
        REQUIRE(table.load_factor() <= table.max_load_factor());
    }

    SECTION("Max load factor setter") {
        CustomTable<int> table;
        
        table.max_load_factor(0.5f);
        REQUIRE(table.max_load_factor() == 0.5f);
        
        for (int i = 0; i < 20; ++i) {
            table.insert(i);
        }
        
        REQUIRE(table.load_factor() <= 0.5f);
    }

    SECTION("Rehash operation") {
        CustomTable<int> table;
        table.max_load_factor(1.0f);
        
        for (int i = 0; i < 10; ++i) {
            table.insert(i);
        }
        
        table.rehash(50);
        
        REQUIRE(table.size() == 10);
        for (int i = 0; i < 10; ++i) {
            REQUIRE(table.contains(i));
        }
    }

    SECTION("Reserve operation") {
        CustomTable<int> table;
        
        table.reserve(100);
        REQUIRE(table.empty());
        
        for (int i = 0; i < 50; ++i) {
            table.insert(i);
        }
        
        REQUIRE(table.load_factor() < table.max_load_factor());
    }
}

TEST_CASE("CustomTable with custom types") {
    struct Point {
        int x, y;
        bool operator==(const Point& other) const {
            return x == other.x && y == other.y;
        }
    };
    
    struct PointHash {
        size_t operator()(const Point& p) const {
            return std::hash<int>{}(p.x) ^ (std::hash<int>{}(p.y) << 1);
        }
    };
    
    SECTION("Custom type insertion and lookup") {
        CustomTable<Point, PointHash> table;
        
        Point p1{1, 2};
        Point p2{3, 4};
        
        table.insert(p1);
        table.insert(p2);
        
        REQUIRE(table.size() == 2);
        REQUIRE(table.contains(p1));
        REQUIRE(table.contains(p2));
        
        auto it = table.find(p1);
        REQUIRE(it != table.end());
        REQUIRE(it->x == 1);
        REQUIRE(it->y == 2);
    }
}

TEST_CASE("CustomTable edge cases") {
    SECTION("Empty table operations") {
        CustomTable<int> table;
        
        REQUIRE(table.find(42) == table.end());
        REQUIRE(table.count(42) == 0);
        REQUIRE_FALSE(table.contains(42));
        REQUIRE(table.erase(42) == 0);
    }

    SECTION("Single element table") {
        CustomTable<int> table;
        table.insert(42);
        
        REQUIRE(table.size() == 1);
        REQUIRE(table.contains(42));
        
        table.erase(42);
        REQUIRE(table.empty());
    }

    SECTION("Large number of elements") {
        CustomTable<int> table;
        
        for (int i = 0; i < 1000; ++i) {
            table.insert(i);
        }
        
        REQUIRE(table.size() == 1000);
        for (int i = 0; i < 1000; ++i) {
            REQUIRE(table.contains(i));
        }
        
        for (int i = 0; i < 500; ++i) {
            table.erase(i);
        }
        
        REQUIRE(table.size() == 500);
        for (int i = 500; i < 1000; ++i) {
            REQUIRE(table.contains(i));
        }
    }

    SECTION("Collision handling") {
        auto bad_hash = [](int x) { return x % 5; };
        CustomTable<int, decltype(bad_hash)> table(10, bad_hash);
        
        for (int i = 0; i < 50; ++i) {
            table.insert(i);
        }
        
        REQUIRE(table.size() == 50);
        for (int i = 0; i < 50; ++i) {
            REQUIRE(table.contains(i));
        }
    }

    SECTION("Deleted element handling") {
        CustomTable<int> table;
        
        for (int i = 0; i < 10; ++i) {
            table.insert(i);
        }
        
        for (int i = 0; i < 5; ++i) {
            table.erase(i);
        }
        
        REQUIRE(table.size() == 5);
        
        for (int i = 5; i < 10; ++i) {
            REQUIRE(table.contains(i));
        }
        
        for (int i = 0; i < 5; ++i) {
            table.insert(i);
        }
        
        REQUIRE(table.size() == 10);
        for (int i = 0; i < 10; ++i) {
            REQUIRE(table.contains(i));
        }
    }
}

TEST_CASE("CustomTable swap operation") {
    SECTION("Swap two tables") {
        CustomTable<int> table1;
        CustomTable<int> table2;
        
        for (int i = 0; i < 5; ++i) {
            table1.insert(i);
        }
        
        for (int i = 5; i < 10; ++i) {
            table2.insert(i);
        }
        
        REQUIRE(table1.size() == 5);
        REQUIRE(table2.size() == 5);
        
        table1.swap(table2);
        
        REQUIRE(table1.size() == 5);
        REQUIRE(table2.size() == 5);
        
        for (int i = 0; i < 5; ++i) {
            REQUIRE(table2.contains(i));
            REQUIRE_FALSE(table1.contains(i));
        }
        
        for (int i = 5; i < 10; ++i) {
            REQUIRE(table1.contains(i));
            REQUIRE_FALSE(table2.contains(i));
        }
    }
}