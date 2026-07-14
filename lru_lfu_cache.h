#pragma once

#include <unordered_map>
#include <list>
#include <iterator>

namespace algo_combo {

// ============ LRU 缓存（哈希 + 双向链表） ============
class LRUCache {
    int capacity;
    std::list<std::pair<int, int>> items; // key, value
    std::unordered_map<int, std::list<std::pair<int, int>>::iterator> cache;

    void moveToFront(int key) {
        auto it = cache[key];
        items.splice(items.begin(), items, it);
    }

public:
    explicit LRUCache(int cap) : capacity(cap) {}

    int get(int key) {
        if (!cache.count(key)) return -1;
        moveToFront(key);
        return cache[key]->second;
    }

    void put(int key, int value) {
        if (cache.count(key)) {
            moveToFront(key);
            cache[key]->second = value;
            return;
        }
        if ((int)items.size() == capacity) {
            int lru_key = items.back().first;
            cache.erase(lru_key);
            items.pop_back();
        }
        items.emplace_front(key, value);
        cache[key] = items.begin();
    }
};

// ============ LFU 缓存（频率桶） ============
class LFUCache {
    int capacity, minFreq;
    struct Node {
        int key, value, freq;
    };
    std::unordered_map<int, std::list<Node>::iterator> keyMap;
    std::unordered_map<int, std::list<Node>> freqMap;

    void updateFreq(int key) {
        auto it = keyMap[key];
        int freq = it->freq;
        freqMap[freq].erase(it);
        if (freqMap[freq].empty()) {
            freqMap.erase(freq);
            if (minFreq == freq) ++minFreq;
        }
        ++freq;
        freqMap[freq].push_front({key, keyMap[key]->value, freq});
        keyMap[key] = freqMap[freq].begin();
    }

public:
    explicit LFUCache(int cap) : capacity(cap), minFreq(0) {}

    int get(int key) {
        if (!keyMap.count(key)) return -1;
        int val = keyMap[key]->value;
        updateFreq(key);
        return val;
    }

    void put(int key, int value) {
        if (capacity == 0) return;
        if (keyMap.count(key)) {
            keyMap[key]->value = value;
            updateFreq(key);
            return;
        }
        if ((int)keyMap.size() == capacity) {
            int evictKey = freqMap[minFreq].back().key;
            freqMap[minFreq].pop_back();
            if (freqMap[minFreq].empty())
                freqMap.erase(minFreq);
            keyMap.erase(evictKey);
        }
        minFreq = 1;
        freqMap[1].push_front({key, value, 1});
        keyMap[key] = freqMap[1].begin();
    }
};

} // namespace algo_combo
