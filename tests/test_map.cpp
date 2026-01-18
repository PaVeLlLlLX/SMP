#include <iostream>
#include <cassert>
#include <string>
#include <vector>
#include <chrono>
#include "persistent/PersistentMap.hpp"
#include "persistent/VersionManager.hpp"

using namespace persistent;
using namespace std::chrono;

void run_map_tests() {
    std::cout << "[Map] Starting tests..." << std::endl;
    VersionManager::reset();

    PersistentMap<std::string, int> pmap;

    VersionManager::newVersion();
    pmap.put("a", 1);
    pmap.put("b", 2);

    VersionManager::newVersion();
    pmap.put("a", 100);
    pmap.put("c", 3);

    assert(pmap.get("a", 1) == 1);
    assert(pmap.get("b", 1) == 2);
    
    bool found_c_v1 = false;
    try { pmap.get("c", 1); found_c_v1 = true; } catch(...) {}
    assert(!found_c_v1); 

    assert(pmap.get("a", 2) == 100);
    assert(pmap.get("b", 2) == 2);
    assert(pmap.get("c", 2) == 3);
    
    std::cout << "  -> Basic logic verified." << std::endl;

    std::cout << "  -> Collision & Stress test..." << std::endl;
    
    VersionManager::newVersion();
    auto start = high_resolution_clock::now();

    const int NUM_ITEMS = 500;
    for (int i = 0; i < NUM_ITEMS; ++i) {
        pmap.put("key_" + std::to_string(i), i);
    }

    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(stop - start);
    std::cout << "     Insert time (500 items, high collision rate): " << duration.count() << " ms" << std::endl;

    assert(pmap.get("key_0", 3) == 0);
    assert(pmap.get("key_499", 3) == 499);
    assert(pmap.get("a", 3) == 100);

    bool found_key0_v2 = false;
    try { pmap.get("key_0", 2); found_key0_v2 = true; } catch(...) {}
    assert(!found_key0_v2);

    std::cout << "  -> Collision resolution works correctly across versions." << std::endl;

    std::cout << "[Map] All tests passed." << std::endl << std::endl;
}