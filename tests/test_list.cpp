#include <iostream>
#include <cassert>
#include <vector>
#include "persistent/PersistentList.hpp"
#include "persistent/VersionManager.hpp"

void run_list_tests() {
    using namespace persistent;
    VersionManager::reset();

    PersistentList<int> list;

    // [10, 20]
    VersionManager::newVersion();
    list.push_back(10);
    list.push_back(20);

    // [10, 20, 30]
    VersionManager::newVersion();
    list.push_back(30);

    assert(list.size(1) == 2);
    assert(list.get_at(0, 1) == 10);
    assert(list.get_at(1, 1) == 20);

    assert(list.size(2) == 3);
    assert(list.get_at(2, 2) == 30);

    std::vector<int> collected_v1;
    list.for_each(1, [&](const int& val){ collected_v1.push_back(val); });
    assert(collected_v1.size() == 2);
    assert(collected_v1[0] == 10);
    assert(collected_v1[1] == 20);

    std::cout << "  -> PersistentList logic verified." << std::endl;
}