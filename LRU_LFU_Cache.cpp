#include <iostream>
#include <vector>
#include <list>
#include <unordered_map>
#include <cassert>
#include <memory>

using namespace std;

/*
    Base cache interface.
    Makes it easy to switch between different cache strategies.
*/
class Cache {
public:
    virtual ~Cache() {}
    virtual int get(int key) = 0;
    virtual void put(int key, int value) = 0;
};

/*
    LRU Cache
    - Uses a doubly linked list + hash map
    - Most recently used item stays at the front
*/
class LRUCache : public Cache {
private:
    size_t capacity;
    list<pair<int, int>> cacheList; // {key, value}
    unordered_map<int, list<pair<int, int>>::iterator> cacheMap;

public:
    explicit LRUCache(size_t cap) : capacity(cap) {}

    int get(int key) override {
        auto it = cacheMap.find(key);
        if (it == cacheMap.end()) {
            return -1;
        }

        // Move accessed item to front
        cacheList.splice(cacheList.begin(), cacheList, it->second);
        return it->second->second;
    }

    void put(int key, int value) override {
        auto it = cacheMap.find(key);

        // Key already exists -> update and move to front
        if (it != cacheMap.end()) {
            it->second->second = value;
            cacheList.splice(cacheList.begin(), cacheList, it->second);
            return;
        }

        // Cache full -> remove least recently used
        if (cacheList.size() == capacity) {
            int oldKey = cacheList.back().first;
            cacheList.pop_back();
            cacheMap.erase(oldKey);
        }

        cacheList.push_front({key, value});
        cacheMap[key] = cacheList.begin();
    }
};

/*
    LFU Cache
    - Evicts least frequently used keys
    - If frequency ties, removes least recently used among them
*/
class LFUCache : public Cache {
private:
    size_t capacity;
    int minFreq;

    // key -> {value, frequency}
    unordered_map<int, pair<int, int>> keyData;

    // frequency -> list of keys
    unordered_map<int, list<int>> freqBuckets;

    // key -> iterator in its frequency list
    unordered_map<int, list<int>::iterator> keyPos;

public:
    explicit LFUCache(size_t cap) : capacity(cap), minFreq(0) {}

    int get(int key) override {
        auto it = keyData.find(key);
        if (it == keyData.end()) {
            return -1;
        }

        int value = it->second.first;
        int freq = it->second.second;

        // Remove from old frequency list
        freqBuckets[freq].erase(keyPos[key]);

        if (freqBuckets[freq].empty()) {
            freqBuckets.erase(freq);
            if (minFreq == freq) {
                minFreq++;
            }
        }

        // Add to next frequency bucket
        freq++;
        it->second.second = freq;
        freqBuckets[freq].push_front(key);
        keyPos[key] = freqBuckets[freq].begin();

        return value;
    }

    void put(int key, int value) override {
        if (capacity == 0) {
            return;
        }

        // If key exists, update value and bump frequency
        if (get(key) != -1) {
            keyData[key].first = value;
            return;
        }

        // Cache full -> evict LFU key
        if (keyData.size() == capacity) {
            int evictKey = freqBuckets[minFreq].back();
            freqBuckets[minFreq].pop_back();

            if (freqBuckets[minFreq].empty()) {
                freqBuckets.erase(minFreq);
            }

            keyData.erase(evictKey);
            keyPos.erase(evictKey);
        }

        // Insert new key
        minFreq = 1;
        keyData[key] = {value, 1};
        freqBuckets[1].push_front(key);
        keyPos[key] = freqBuckets[1].begin();
    }
};


    //Simple test runner.

void runTests() {
    cout << "Running LRU tests...\n";

    unique_ptr<Cache> lru(new LRUCache(2));
    lru->put(1, 10);
    lru->put(2, 20);

    int v1 = lru->get(1);
    assert(v1 == 10);

    lru->put(3, 30); 
    assert(lru->get(2) == -1);
    assert(lru->get(3) == 30);

    cout << "LRU passed.\n\n";

    cout << "Running LFU tests...\n";

    unique_ptr<Cache> lfu(new LFUCache(2));
    lfu->put(1, 100);
    lfu->put(2, 200);

    assert(lfu->get(1) == 100); 
    lfu->put(3, 300);          

    assert(lfu->get(2) == -1);
    assert(lfu->get(3) == 300);
    assert(lfu->get(1) == 100);

    cout << "LFU passed.\n\n";
}

int main() {
    runTests();
    cout << "All cache tests completed successfully.\n";
    return 0;
}
