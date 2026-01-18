#include <iostream>
#include <cassert>
#include <chrono>
#include "persistent/PersistentVector.hpp"
#include "persistent/VersionManager.hpp"

using namespace persistent;
using namespace std::chrono;

void run_vector_tests() {
    std::cout << "[Vector] Starting tests..." << std::endl;
    VersionManager::reset();

    PersistentVector<int> vec;

    VersionManager::newVersion();
    vec.push_back(10);
    vec.push_back(20);
    
    assert(vec.size() == 2);
    assert(vec[0] == 10);
    assert(vec[1] == 20);

    VersionManager::newVersion();
    vec.set(0, 999);
    vec.push_back(30);

    assert(vec.size() == 3);
    assert(vec[0] == 999);

    VersionManager::newVersion();
    vec.pop_back();

    assert(vec.size() == 2);

    assert(vec.size(1) == 2);
    assert(vec.get(0, 1) == 10);
    assert(vec.get(1, 1) == 20);

    assert(vec.size(2) == 3);
    assert(vec.get(0, 2) == 999);
    assert(vec.get(2, 2) == 30);
    
    std::cout << "  -> Time travel verified." << std::endl;

    VersionManager::undo();
    VersionManager::undo();
    assert(VersionManager::getCurrentVersion() == 1);
    assert(vec.size() == 2);
    assert(vec[0] == 10);

    VersionManager::newVersion();
    vec.set(0, 555);
    
    assert(vec[0] == 555);

    assert(vec.get(0, 1) == 10);

    std::cout << "  -> History overwrite on Undo+Modify verified." << std::endl;

    bool caught = false;
    try {
        vec.get(100, 1);
    } catch (const std::out_of_range&) {
        caught = true;
    }
    assert(caught);
    std::cout << "  -> Boundary checks verified." << std::endl;

    std::cout << "  -> Performance test..." << std::endl;
    VersionManager::newVersion();
    
    const int NUM_OPS = 100000;
    auto start = high_resolution_clock::now();
    for(int i=0; i<NUM_OPS; ++i) {
        vec.push_back(i);
    }
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(stop - start);
    
    std::cout << "     Push_back 100k items: " << duration.count() << " ms" << std::endl;
    
    start = high_resolution_clock::now();
    long long sum = 0;
    for(int i=0; i<NUM_OPS; ++i) {
        sum += vec[i];
    }
    stop = high_resolution_clock::now();
    duration = duration_cast<milliseconds>(stop - start);
    std::cout << "     Read 100k items (Random Access): " << duration.count() << " ms" << std::endl;

    std::cout << "[Vector] All tests passed." << std::endl << std::endl;
}