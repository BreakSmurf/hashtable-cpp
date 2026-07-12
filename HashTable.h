#pragma once
#include <string>
#include <vector>
#include <functional>
#include <stdexcept>
#include <optional>

// Custom hash table implemented from scratch using open addressing
// with linear probing. Supports insert, lookup, remove, and resizing.
template <typename K, typename V>
class HashTable {
public:
    explicit HashTable(size_t capacity = 16)
        : capacity_(capacity), size_(0), buckets_(capacity) {}

    void insert(const K& key, const V& value) {
        if (static_cast<double>(size_ + 1) / capacity_ > loadFactorThreshold_) {
            resize(capacity_ * 2);
        }

        size_t idx = indexFor(key);
        size_t start = idx;
        while (buckets_[idx].state == State::Occupied) {
            if (buckets_[idx].key == key) {
                buckets_[idx].value = value; // update existing
                return;
            }
            idx = (idx + 1) % capacity_;
            if (idx == start) throw std::runtime_error("HashTable is full");
        }
        buckets_[idx] = Entry{key, value, State::Occupied};
        ++size_;
    }

    std::optional<V> find(const K& key) const {
        size_t idx = indexFor(key);
        size_t start = idx;
        while (buckets_[idx].state != State::Empty) {
            if (buckets_[idx].state == State::Occupied && buckets_[idx].key == key) {
                return buckets_[idx].value;
            }
            idx = (idx + 1) % capacity_;
            if (idx == start) break;
        }
        return std::nullopt;
    }

    bool remove(const K& key) {
        size_t idx = indexFor(key);
        size_t start = idx;
        while (buckets_[idx].state != State::Empty) {
            if (buckets_[idx].state == State::Occupied && buckets_[idx].key == key) {
                buckets_[idx].state = State::Deleted;
                --size_;
                return true;
            }
            idx = (idx + 1) % capacity_;
            if (idx == start) break;
        }
        return false;
    }

    bool contains(const K& key) const { return find(key).has_value(); }
    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

private:
    enum class State { Empty, Occupied, Deleted };

    struct Entry {
        K key{};
        V value{};
        State state = State::Empty;
    };

    size_t indexFor(const K& key) const {
        return std::hash<K>{}(key) % capacity_;
    }

    void resize(size_t newCapacity) {
        std::vector<Entry> old = std::move(buckets_);
        buckets_ = std::vector<Entry>(newCapacity);
        capacity_ = newCapacity;
        size_ = 0;
        for (auto& e : old) {
            if (e.state == State::Occupied) {
                insert(e.key, e.value);
            }
        }
    }

    size_t capacity_;
    size_t size_;
    std::vector<Entry> buckets_;
    static constexpr double loadFactorThreshold_ = 0.7;
};
