#include "persistent/VersionManager.hpp"
#include "persistent/TransactionManager.hpp"

namespace persistent {
    int VersionManager::getCurrentVersion() {
        return TransactionManager::getCurrentGlobalVersion();
    }

    int VersionManager::newVersion() {
        return TransactionManager::manualIncrementVersion();
    }

    bool VersionManager::undo() {
        return TransactionManager::manualUndo();
    }

    bool VersionManager::redo() {
        return TransactionManager::manualRedo();
    }

    void VersionManager::reset() {
        TransactionManager::reset();
    }
}