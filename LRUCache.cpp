#include <iostream>
#include <list>
#include <unordered_map>
#include <cassert>

using namespace std;

class LRUCache {
private:
    size_t capacity;   // use size_t to match STL container sizes

    // Doubly Linked List:
    // front  -> most recently used
    // back   -> least recently used
    list<pair<int, int>> cache;

    // HashMap: key -> iterator in cache list
    unordered_map<int, list<pair<int, int>>::iterator> pos;

public:
    explicit LRUCache(size_t cap) : capacity(cap) {}

    int get(int key) {
        auto it = pos.find(key);
        if (it == pos.end())
            return -1;

        // Move accessed node to front (MRU)
        cache.splice(cache.begin(), cache, it->second);
        return it->second->second;
    }

    void put(int key, int value) {
        if (capacity == 0) return;

        auto it = pos.find(key);

        // Case 1: update existing key
        if (it != pos.end()) {
            it->second->second = value;
            cache.splice(cache.begin(), cache, it->second);
            return;
        }

        // Case 2: evict LRU if cache is full
        if (cache.size() == capacity) {
            int lruKey = cache.back().first;
            cache.pop_back();
            pos.erase(lruKey);
        }

        // Insert new key as MRU
        cache.emplace_front(key, value);
        pos[key] = cache.begin();
    }
};

/* ----------- Test Cases ----------- */

void runTests() {
    LRUCache cache(2);

    cache.put(1, 1);
    cache.put(2, 2);
    assert(cache.get(1) == 1);

    cache.put(3, 3);   // evicts key 2
    assert(cache.get(2) == -1);

    cache.put(4, 4);   // evicts key 1
    assert(cache.get(1) == -1);
    assert(cache.get(3) == 3);
    assert(cache.get(4) == 4);

    cout << "All test cases passed successfully.\n";
}

int main() {
    runTests();
    return 0;
}
