#include <iostream>
#include <cassert>
#include <vector>
#include <chrono>
#include "persistent/PersistentList.hpp"
#include "persistent/VersionManager.hpp"

using namespace persistent;
using namespace std::chrono;

void run_list_tests() {
    std::cout << "[List] Starting tests..." << std::endl;
    VersionManager::reset();

    PersistentList<int> list;

    VersionManager::newVersion();
    list.push_back(10);
    list.push_back(20);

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

    std::cout << "  -> Basic logic verified." << std::endl;

    std::cout << "  -> Testing Undo/Redo..." << std::endl;
    
    VersionManager::undo();
    assert(VersionManager::getCurrentVersion() == 1);
    assert(list.size() == 2);

    assert(list.get_at(1, 1) == 20);

    VersionManager::redo();
    assert(VersionManager::getCurrentVersion() == 2);
    assert(list.size() == 3);
    assert(list.get_at(2, 2) == 30);

    std::cout << "  -> Undo/Redo verified." << std::endl;

    std::cout << "  -> Performance test (10,000 elements)..." << std::endl;
    
    VersionManager::newVersion();
    auto start = high_resolution_clock::now();
    
    const int NUM_ELEMENTS = 10000;
    for (int i = 0; i < NUM_ELEMENTS; ++i) {
        list.push_back(i);
    }
    
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(stop - start);
    
    std::cout << "     Insert time: " << duration.count() << " ms" << std::endl;
    assert(list.size() == 3 + NUM_ELEMENTS);

    start = high_resolution_clock::now();
    int count = 0;
    list.for_each(VersionManager::getCurrentVersion(), [&](const int& val) {
        count++;
    });
    stop = high_resolution_clock::now();
    duration = duration_cast<milliseconds>(stop - start);
    
    assert(count == 3 + NUM_ELEMENTS);
    std::cout << "     Traversal time: " << duration.count() << " ms" << std::endl;

    std::cout << "[List] All tests passed." << std::endl << std::endl;
}