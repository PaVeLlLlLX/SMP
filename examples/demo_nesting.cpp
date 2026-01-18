#include <iostream>
#include <string>
#include "persistent/VersionManager.hpp"
#include "persistent/PersistentVector.hpp"

using namespace persistent;
using namespace std;

void print_nested(const PersistentVector<PersistentVector<int>>& outer, int ver) {
    cout << "Version " << ver << " state:\n";
    size_t outerSize = outer.size(ver);
    cout << "  Outer Vector Size: " << outerSize << endl;
    for (size_t i = 0; i < outerSize; ++i) {
        PersistentVector<int> inner = outer.get(i, ver);
        cout << "    Inner[" << i << "]: [ ";
        size_t innerSize = inner.size(ver);
        for (size_t j = 0; j < innerSize; ++j) {
            cout << inner.get(j, ver) << " ";
        }
        cout << "]\n";
    }
}

int main() {
    cout << "=== DEMO: Arbitrary Nesting & Cascading Undo ===\n";
    VersionManager::reset();

    PersistentVector<PersistentVector<int>> matrix;

    VersionManager::newVersion(); 
    matrix.push_back(PersistentVector<int>()); 
    matrix.push_back(PersistentVector<int>()); 
    
    cout << "Init complete.\n";

    VersionManager::newVersion();
    PersistentVector<int> v0 = matrix[0]; 
    v0.push_back(10);
    v0.push_back(20);
    matrix.set(0, v0); 
    cout << "Modified Inner[0] -> [10, 20]\n";

    VersionManager::newVersion();
    PersistentVector<int> v1 = matrix[1];
    v1.push_back(999);
    matrix.set(1, v1);
    cout << "Modified Inner[1] -> [999]\n";

    print_nested(matrix, 3);

    cout << "\n[!] Performing UNDO to V2...\n";
    VersionManager::undo(); 
    print_nested(matrix, 2); 

    return 0;
}