#pragma once

#include <vector>
#include <memory>
#include <functional>
#include "FatNodeEntry.hpp"
#include "TransactionManager.hpp"

namespace persistent {

    template <typename T>
    class PersistentList {
    private:
        struct Node {
            FatNodeEntry<T> data;
            FatNodeEntry<Node*> next;
            FatNodeEntry<Node*> prev;

            Node(const T& val) : data(val), next(nullptr), prev(nullptr) {}
        };

        FatNodeEntry<Node*> head;
        FatNodeEntry<Node*> tail;
        FatNodeEntry<size_t> logicalSize;

        std::vector<Node*> allNodes;

    public:
        PersistentList() : head(nullptr), tail(nullptr), logicalSize(0) {}

        ~PersistentList() {
            for (auto node : allNodes) delete node;
        }

        size_t size(int version) const {
            return logicalSize.get(version);
        }

        size_t size() const {
            return logicalSize.getCurrent();
        }

        void push_back(const T& value) {
            Node* newNode = new Node(value);
            allNodes.push_back(newNode);

            Node* currentTail = tail.getCurrent();

            if (currentTail) {
                currentTail->next.set(newNode);
                newNode->prev.set(currentTail);
            } else {
                head.set(newNode);
            }

            tail.set(newNode);
            logicalSize.set(logicalSize.getCurrent() + 1);
        }

        void for_each(int version, std::function<void(const T&)> callback) const {
            Node* current = head.get(version);
            while (current != nullptr) {
                callback(current->data.get(version));
                current = current->next.get(version);
            }
        }
        
        T get_at(size_t index, int version) const {
             if (index >= size(version)) throw std::out_of_range("Index out of range");
             
             Node* current = head.get(version);
             for (size_t i = 0; i < index; ++i) {
                 current = current->next.get(version);
             }
             return current->data.get(version);
        }
    };
}