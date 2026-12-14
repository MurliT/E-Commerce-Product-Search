#ifndef HASH_MAP_H
#define HASH_MAP_H

#include <vector>
#include <string>
#include <stdexcept>
#include <utility>

template <typename K, typename V>
struct HashNode {
    K key;
    V value;
    HashNode* next;

    HashNode(K k, V v) : key(k), value(v), next(nullptr) {}
};

template <typename K, typename V>
class CustomHashMap {
private:
    std::vector<HashNode<K, V>*> buckets;
    size_t capacity;
    size_t size;

    size_t hashFunction(const K& key) const {
        std::hash<K> hasher;
        return hasher(key) % capacity;
    }

public:
    CustomHashMap(size_t initialCapacity = 31) : capacity(initialCapacity), size(0) {
        buckets.resize(capacity, nullptr);
    }

    ~CustomHashMap() {
        clear();
    }

    void clear() {
        for (size_t i = 0; i < capacity; ++i) {
            HashNode<K, V>* curr = buckets[i];
            while (curr != nullptr) {
                HashNode<K, V>* prev = curr;
                curr = curr->next;
                delete prev;
            }
            buckets[i] = nullptr;
        }
        size = 0;
    }

    void put(const K& key, const V& value) {
        size_t bucketIndex = hashFunction(key);
        HashNode<K, V>* curr = buckets[bucketIndex];

        while (curr != nullptr) {
            if (curr->key == key) {
                curr->value = value; // Update existing
                return;
            }
            curr = curr->next;
        }

        // Insert new at head of bucket chain
        HashNode<K, V>* newNode = new HashNode<K, V>(key, value);
        newNode->next = buckets[bucketIndex];
        buckets[bucketIndex] = newNode;
        size++;
    }

    bool get(const K& key, V& outValue) const {
        size_t bucketIndex = hashFunction(key);
        HashNode<K, V>* curr = buckets[bucketIndex];

        while (curr != nullptr) {
            if (curr->key == key) {
                outValue = curr->value;
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    bool contains(const K& key) const {
        V dummy;
        return get(key, dummy);
    }

    bool remove(const K& key) {
        size_t bucketIndex = hashFunction(key);
        HashNode<K, V>* curr = buckets[bucketIndex];
        HashNode<K, V>* prev = nullptr;

        while (curr != nullptr) {
            if (curr->key == key) {
                if (prev == nullptr) {
                    buckets[bucketIndex] = curr->next;
                } else {
                    prev->next = curr->next;
                }
                delete curr;
                size--;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    size_t getSize() const { return size; }

    std::vector<std::pair<K, V>> getAllPairs() const {
        std::vector<std::pair<K, V>> pairs;
        for (size_t i = 0; i < capacity; ++i) {
            HashNode<K, V>* curr = buckets[i];
            while (curr != nullptr) {
                pairs.push_back({curr->key, curr->value});
                curr = curr->next;
            }
        }
        return pairs;
    }
};

#endif // HASH_MAP_H
