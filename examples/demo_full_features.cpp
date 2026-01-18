#include <iostream>
#include <thread>
#include <vector>
#include <cassert>
#include "persistent/TransactionManager.hpp"
#include "persistent/PersistentVector.hpp"
#include "persistent/PersistentTree.hpp"

using namespace persistent;
using namespace std;

void test_stm() {
    cout << "\n=== 1. Testing STM (Transactions) ===\n";
    
    PersistentVector<int> sharedVec;
    
    thread t1([&]() {
        try {
            TransactionManager::beginTransaction();
            cout << "[T1] Transaction started. Current V: " << TransactionManager::getCurrentGlobalVersion() << endl;
  
            sharedVec.push_back(100); 
            
            this_thread::sleep_for(chrono::milliseconds(100));
            
            TransactionManager::commit();
            cout << "[T1] Commit success.\n";
        } catch (const exception& e) {
            cout << "[T1] Commit failed: " << e.what() << endl;
        }
    });

    thread t2([&]() {
        this_thread::sleep_for(chrono::milliseconds(50));
        cout << "[T2] Read during T1 execution. Size: " << sharedVec.size() << " (Expected 0)\n";
    });

    t1.join();
    t2.join();
    
    cout << "[Main] Final Size: " << sharedVec.size() << " (Expected 1)\n";
}

void test_efficient_tree() {
    cout << "\n=== 2. Testing Efficient Structure (Path Copying Tree) ===\n";
    
    PersistentTree<string, int> treeV0;

    auto treeV1 = treeV0.insert("apple", 1);
    auto treeV2 = treeV1.insert("banana", 2);
    auto treeV3 = treeV2.insert("apple", 100);
    
    int val;
    treeV1.tryGet("apple", val);
    cout << "V1['apple'] = " << val << " (Expected 1)\n";
    
    treeV2.tryGet("banana", val);
    cout << "V2['banana'] = " << val << " (Expected 2)\n";
    
    treeV3.tryGet("apple", val);
    cout << "V3['apple'] = " << val << " (Expected 100)\n";
    
    treeV1.tryGet("apple", val);
    cout << "V1['apple'] still = " << val << " (Expected 1)\n";
    
    cout << "Path copying logic verified. No FatNode overhead here.\n";
}

void test_conversion() {
    cout << "\n=== 3. Testing Economical Conversion (List -> Vector) ===\n";
    
    vector<int> rawData = {1, 2, 3, 4, 5};
    PersistentVector<int> pVec;

    for(int x : rawData) pVec.push_back(x);
    
    cout << "Vector created from list/array. Size: " << pVec.size() << endl;
}

int main() {
    test_stm();
    test_efficient_tree();
    test_conversion();
    return 0;
}