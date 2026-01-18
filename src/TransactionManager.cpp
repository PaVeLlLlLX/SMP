#include "persistent/TransactionManager.hpp"
#include <stdexcept>

namespace persistent {

    std::atomic<TransactionManager::Version> TransactionManager::globalVersion{0};
    std::recursive_mutex TransactionManager::globalLock;

    // для каждого потока отдельная транзакция
    TransactionManager::TransactionContext& TransactionManager::getLocalTransaction() {
        thread_local TransactionContext ctx;
        return ctx;
    }

    void TransactionManager::beginTransaction() {
        auto& tx = getLocalTransaction();
        if (tx.active) throw std::runtime_error("Transaction already started");
        tx.active = true;
        tx.startVersion = globalVersion.load();
        tx.readSet.clear();
        tx.pendingCommits.clear();
    }

    void TransactionManager::commit() {
        auto& tx = getLocalTransaction();
        if (!tx.active) return;

        std::lock_guard<std::recursive_mutex> lock(globalLock);

        if (globalVersion.load() != tx.startVersion) {
            rollback();
            throw std::runtime_error("STM Conflict: Concurrent modification detected");
        }

        for (auto& [addr, committer] : tx.pendingCommits) {
            committer();
        }

        globalVersion.fetch_add(1);
        
        tx.active = false;
        tx.pendingCommits.clear();
        tx.readSet.clear();
    }

    void TransactionManager::rollback() {
        auto& tx = getLocalTransaction();
        tx.active = false;
        tx.pendingCommits.clear();
        tx.readSet.clear();
    }

    bool TransactionManager::isInTransaction() {
        return getLocalTransaction().active;
    }

    void TransactionManager::logRead(const void* address) {
        auto& tx = getLocalTransaction();
        if (tx.active) tx.readSet.insert(address);
    }
}