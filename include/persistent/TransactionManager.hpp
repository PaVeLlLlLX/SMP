#pragma once

#include <atomic>
#include <mutex>
#include <map>
#include <set>
#include <thread>
#include <vector>
#include <functional>

namespace persistent {

    class TransactionManager {
    public:
        using Version = int;

        static Version getCurrentGlobalVersion() {
            return globalVersion.load();
        }

        static void beginTransaction();
        static void commit();
        static void rollback();
        static bool isInTransaction();

        static void logRead(const void* address);

        template<typename T>
        static void bufferWrite(const void* address, const T& val, std::function<void()> committer) {
            auto& tx = getLocalTransaction();
            tx.pendingCommits[address] = committer;
        }

        static int manualIncrementVersion() {
            return globalVersion.fetch_add(1) + 1;
        }

        // Undo
        static bool manualUndo() {
            int current = globalVersion.load();
            if (current > 0) {
                globalVersion.store(current - 1);
                return true;
            }
            return false;
        }

        // Redo
        static bool manualRedo() {
            globalVersion.fetch_add(1);
            return true;
        }

        static void reset() {
            globalVersion.store(0);
        }

    private:
        struct TransactionContext {
            bool active = false;
            Version startVersion = 0;
            std::set<const void*> readSet;
            std::map<const void*, std::function<void()>> pendingCommits;
        };

        static std::atomic<Version> globalVersion;
        static std::recursive_mutex globalLock;

        static TransactionContext& getLocalTransaction();
    };
}