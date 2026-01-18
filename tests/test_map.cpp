#include <iostream>
#include <cassert>
#include <string>
#include "persistent/PersistentMap.hpp"
#include "persistent/VersionManager.hpp"

void run_map_tests() {
    using namespace persistent;
    VersionManager::reset();

    PersistentMap<std::string, int> pmap;

    // {"a": 1, "b": 2}
    VersionManager::newVersion();
    pmap.put("a", 1);
    pmap.put("b", 2);

    // {"a": 100} , "c": 3 (новое)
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

    std::cout << "  -> PersistentMap logic verified." << std::endl;
}