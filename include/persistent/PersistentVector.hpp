#pragma once

#include <vector>
#include <stdexcept>
#include "FatNodeEntry.hpp"
#include "TransactionManager.hpp"

namespace persistent {

    template <typename T>
    class PersistentVector {
    private:
        std::vector<FatNodeEntry<T>> data;
        FatNodeEntry<size_t> logicalSize;

    public:
        PersistentVector() : logicalSize(0) {}

        size_t size(int version) const {
            return logicalSize.get(version);
        }

        size_t size() const {
            return logicalSize.getCurrent();
        }

        T get(size_t index, int version) const {
            if (index >= size(version)) {
                throw std::out_of_range("Index out of range for the requested version");
            }
            return data[index].get(version);
        }

        T operator[](size_t index) const {
            if (index >= size()) {
                throw std::out_of_range("Index out of range");
            }
            return data[index].getCurrent();
        }

        void push_back(const T& value) {
            size_t currentSz = logicalSize.getCurrent();

            if (currentSz >= data.size()) {
                data.emplace_back(value);
                data.back().set(value); 
            } else {
                data[currentSz].set(value);
            }

            logicalSize.set(currentSz + 1);
        }

        void pop_back() {
            size_t currentSz = logicalSize.getCurrent();
            if (currentSz == 0) {
                throw std::underflow_error("Vector is empty");
            }
            logicalSize.set(currentSz - 1);
        }

        void set(size_t index, const T& value) {
            if (index >= logicalSize.getCurrent()) {
                 throw std::out_of_range("Index out of range");
            }
            data[index].set(value);
        }
    };
}