#pragma once

#include <vector>
#include <algorithm>
#include "TransactionManager.hpp"

namespace persistent {

    template <typename T>
    class FatNodeEntry {
    private:
        struct VersionedValue {
            int version;
            T value;
        };
        std::vector<VersionedValue> history;

    public:
        FatNodeEntry() {
            history.push_back({0, T{}});
        }

        explicit FatNodeEntry(const T& initialValue) {
            history.push_back({0, initialValue});
        }

        // Универсальный SET работает и для STM, и для обычного использования
        void set(const T& value) {
            if (TransactionManager::isInTransaction()) {
                TransactionManager::bufferWrite(this, value, [this, value]() {
                    this->commitValue(TransactionManager::getCurrentGlobalVersion() + 1, value);
                });
            } else {
                // Режим Legacy/Manual. прямо в текущую версию.
                this->commitValue(TransactionManager::getCurrentGlobalVersion(), value);
            }
        }
        
        void commitValue(int version, const T& value) {
            // Очистка будущего при перезаписи истории для Undo Redo
            while (!history.empty() && history.back().version > version) {
                history.pop_back();
            }

            if (!history.empty() && history.back().version == version) {
                history.back().value = value;
            } else {
                history.push_back({version, value});
            }
        }

        T get(int version) const {
            if (history.empty()) return T{};
            auto it = std::upper_bound(history.begin(), history.end(), version,
                [](int val, const VersionedValue& entry) { return val < entry.version; });
            if (it == history.begin()) return T{}; 
            return std::prev(it)->value;
        }
        
        T getCurrent() const {
             TransactionManager::logRead(this);
             return get(TransactionManager::getCurrentGlobalVersion());
        }
    };
}