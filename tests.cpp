#include "HashTable.h"
#include <iostream>
#include <string>
#include <cassert>

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& name) {
    if (condition) {
        std::cout << "  [OK]   " << name << "\n";
        ++passed;
    } else {
        std::cout << "  [FAIL] " << name << "\n";
        ++failed;
    }
}

void test_insert_and_find() {
    std::cout << "test_insert_and_find\n";
    HashTable<std::string, int> table;
    table.insert("apples", 10);
    table.insert("bananas", 5);

    check(table.find("apples").value_or(-1) == 10, "apples == 10");
    check(table.find("bananas").value_or(-1) == 5, "bananas == 5");
    check(!table.find("cherries").has_value(), "cherries not found");
}

void test_update_existing_key() {
    std::cout << "test_update_existing_key\n";
    HashTable<std::string, int> table;
    table.insert("x", 1);
    table.insert("x", 2);
    check(table.find("x").value_or(-1) == 2, "x updated to 2");
    check(table.size() == 1, "size stays 1 after update");
}

void test_remove() {
    std::cout << "test_remove\n";
    HashTable<std::string, int> table;
    table.insert("a", 1);
    table.insert("b", 2);
    check(table.remove("a") == true, "remove existing key returns true");
    check(!table.find("a").has_value(), "a is gone after remove");
    check(table.find("b").value_or(-1) == 2, "b still present");
    check(table.remove("nope") == false, "remove missing key returns false");
}

void test_resize_preserves_data() {
    std::cout << "test_resize_preserves_data (forces multiple resizes)\n";
    HashTable<int, int> table(4);
    for (int i = 0; i < 1000; ++i) {
        table.insert(i, i * i);
    }
    bool allCorrect = true;
    for (int i = 0; i < 1000; ++i) {
        if (table.find(i).value_or(-1) != i * i) {
            allCorrect = false;
            break;
        }
    }
    check(allCorrect, "all 1000 keys survive multiple resizes");
    check(table.size() == 1000, "size == 1000");
}

int main() {
    test_insert_and_find();
    test_update_existing_key();
    test_remove();
    test_resize_preserves_data();

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
