#include <iostream>
#include <cassert>
#include "persistent/PersistentVector.hpp"
#include "persistent/VersionManager.hpp"

void run_vector_tests() {
    using namespace persistent;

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
    assert(vec[1] == 20);
    assert(vec[2] == 30);

    VersionManager::newVersion();
    vec.pop_back();

    assert(vec.size() == 2);
    assert(vec[0] == 999);

    assert(vec.size(1) == 2);
    assert(vec.get(0, 1) == 10);
    assert(vec.get(1, 1) == 20);

    assert(vec.size(2) == 3);
    assert(vec.get(0, 2) == 999);
    assert(vec.get(2, 2) == 30);
    
    std::cout << "  -> PersistentVector logic verified." << std::endl;
}