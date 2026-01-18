#include <iostream>
#include <string>
#include <vector>
#include "persistent/VersionManager.hpp"
#include "persistent/PersistentVector.hpp"

using namespace persistent;
using namespace std;

int main() {
    cout << "=== Persistent Data Structures Demo (with Undo/Redo) ===\n";
    VersionManager::reset();

    PersistentVector<string> vec;
    
    cout << "V0: Empty vector\n";

    VersionManager::newVersion();
    vec.push_back("A");
    cout << "V1: Added 'A'. Current: " << vec[0] << endl;

    VersionManager::newVersion();
    vec.push_back("B");
    cout << "V2: Added 'B'. Current size: " << vec.size() << endl;

    cout << "\n[!] Performing UNDO (Reverting to V1)...\n";
    VersionManager::undo();
    
    cout << "Current Global Version: " << VersionManager::getCurrentVersion() << endl;
    cout << "Vector size: " << vec.size() << " (Expected: 1)\n";
    if(vec.size() > 0) cout << "Vector[0]: " << vec[0] << " (Expected: A)\n";

    cout << "\n[!] Performing REDO (Restoring V2)...\n";
    VersionManager::redo();
    cout << "Current Global Version: " << VersionManager::getCurrentVersion() << endl;
    cout << "Vector size: " << vec.size() << " (Expected: 2)\n";

    return 0;
}