#pragma once

#include <vector>
#include <functional>
#include <stdexcept>
#include "FatNodeEntry.hpp"
#include "TransactionManager.hpp"

namespace persistent {

    template <typename K, typename V>
    class PersistentMap {
    private:
        struct MapNode {
            K key;
            FatNodeEntry<V> value;
            FatNodeEntry<MapNode*> next;

            MapNode(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
        };

        static const size_t BUCKET_COUNT = 128;
        
        std::vector<FatNodeEntry<MapNode*>> buckets;
        std::vector<MapNode*> allNodes;

        size_t getBucketIndex(const K& key) const {
            return std::hash<K>{}(key) % BUCKET_COUNT;
        }

    public:
        PersistentMap() {
            buckets.resize(BUCKET_COUNT);
        }

        ~PersistentMap() {
            for (auto node : allNodes) delete node;
        }

        void put(const K& key, const V& val) {
            size_t idx = getBucketIndex(key);
            MapNode* current = buckets[idx].getCurrent();
            
            while (current != nullptr) {
                if (current->key == key) {
                    current->value.set(val); // Без версии
                    return;
                }
                current = current->next.getCurrent();
            }

            MapNode* newNode = new MapNode(key, val);
            allNodes.push_back(newNode);
            
            MapNode* oldHead = buckets[idx].getCurrent();
            newNode->next.set(oldHead); // Без версии
            buckets[idx].set(newNode);  // Без версии
        }

        bool try_get(const K& key, V& outVal, int version) const {
            size_t idx = getBucketIndex(key);
            MapNode* current = buckets[idx].get(version);

            while (current != nullptr) {
                if (current->key == key) {
                    outVal = current->value.get(version);
                    return true;
                }
                current = current->next.get(version);
            }
            return false;
        }
        
        V get(const K& key, int version) const {
            V val;
            if (try_get(key, val, version)) {
                return val;
            }
            throw std::runtime_error("Key not found");
        }
    };
}