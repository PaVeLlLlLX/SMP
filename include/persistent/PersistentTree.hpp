#pragma once

#include <memory>
#include <utility>

namespace persistent {
    template <typename K, typename V>
    class PersistentTree {
    private:
        struct Node {
            K key;
            V value;
            std::shared_ptr<Node> left;
            std::shared_ptr<Node> right;

            Node(K k, V v, std::shared_ptr<Node> l, std::shared_ptr<Node> r)
                : key(k), value(v), left(l), right(r) {}
        };

        std::shared_ptr<Node> root;

        PersistentTree(std::shared_ptr<Node> r) : root(r) {}

        // Рекурсивная вставка
        std::shared_ptr<Node> insertInternal(std::shared_ptr<Node> node, const K& key, const V& val) const {
            if (!node) {
                return std::make_shared<Node>(key, val, nullptr, nullptr);
            }

            if (key < node->key) {
                // Копирование текущего узла, но с новым левым поддеревом
                return std::make_shared<Node>(node->key, node->value, 
                    insertInternal(node->left, key, val), node->right);
            } else if (key > node->key) {
                // Копирование текущего узла, но с новым правым поддеревом
                return std::make_shared<Node>(node->key, node->value, 
                    node->left, insertInternal(node->right, key, val));
            } else {
                // Ключ совпал - создаем копию узла
                return std::make_shared<Node>(key, val, node->left, node->right);
            }
        }

        bool findInternal(std::shared_ptr<Node> node, const K& key, V& outVal) const {
            if (!node) return false;
            if (key == node->key) {
                outVal = node->value;
                return true;
            }
            if (key < node->key) return findInternal(node->left, key, outVal);
            return findInternal(node->right, key, outVal);
        }

    public:
        PersistentTree() : root(nullptr) {}

        PersistentTree insert(const K& key, const V& val) const {
            return PersistentTree(insertInternal(root, key, val));
        }

        bool tryGet(const K& key, V& outVal) const {
            return findInternal(root, key, outVal);
        }
        bool isEmpty() const { return root == nullptr; }
    };
}