# LRU & LFU Cache Implementation (C++)

This project implements two commonly used cache eviction strategies:
**Least Recently Used (LRU)** and **Least Frequently Used (LFU)**.

The goal was to understand how real-world caches achieve constant-time
operations while managing eviction efficiently under memory constraints.

---

## 📌 Implemented Caches

### 🔹 LRU Cache
- Evicts the least recently accessed key
- Uses a hash map for fast lookup and a doubly linked list to track usage order
- Ensures O(1) time complexity for both `get` and `put`

### 🔹 LFU Cache
- Evicts the least frequently accessed key
- Resolves frequency ties using least-recently-used order
- Maintains frequency buckets to guarantee O(1) operations

---

## ⚙️ Design Highlights
- Common cache interface for easy strategy swapping
- Clean separation of eviction logic
- Manual test cases using `assert` for correctness verification

---

## 🧪 Testing
The project includes basic test scenarios covering:
- Cache hits and misses
- Eviction correctness
- Frequency-based replacement (LFU)

---

## 🛠️ Tech Stack
- **Language:** C++
- **Data Structures:** `unordered_map`, `list`
- **Concepts:** Hashing, Linked Lists, OOP, Cache Eviction Policies

---

## 🚀 Future Improvements
- Cache statistics (hit/miss ratio)
- Thread-safe access using mutex
- TTL-based expiration support

---