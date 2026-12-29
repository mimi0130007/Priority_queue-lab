
#pragma once

#include "HeapBase.hpp"
#include <stdexcept>
#include <utility>
#include <vector>

namespace pq_lab {

template<typename T = int, std::size_t D = 2>
class IndexMinPQ : public HeapBase<int, D> {

private:
    using Base = HeapBase<int, D>;

    std::size_t capacity_;
    std::vector<T> keys_;
    std::vector<int> qp_;

    void adjustUp(std::size_t pos) {
        auto comp = [this](std::size_t i, std::size_t j) {
            return keys_[this->heap_[i]] < keys_[this->heap_[j]];
        };

        auto swp = [this](std::size_t i, std::size_t j) {
            std::swap(this->heap_[i], this->heap_[j]);
            qp_[this->heap_[i]] = static_cast<int>(i);
            qp_[this->heap_[j]] = static_cast<int>(j);
        };

        this->siftUp(pos, comp, swp);
    }

    void adjustDown(std::size_t pos) {
        auto comp = [this](std::size_t i, std::size_t j) {
            return keys_[this->heap_[i]] < keys_[this->heap_[j]];
        };

        auto swp = [this](std::size_t i, std::size_t j) {
            std::swap(this->heap_[i], this->heap_[j]);
            qp_[this->heap_[i]] = static_cast<int>(i);
            qp_[this->heap_[j]] = static_cast<int>(j);
        };

        this->siftDown(pos, comp, swp);
    }

    void adjustSwapRootWithLast() {
        std::size_t last = this->heap_.size() - 1;

        std::swap(this->heap_[0], this->heap_[last]);

        qp_[this->heap_[0]] = 0;
        qp_[this->heap_[last]] = static_cast<int>(last);
    }

public:

    explicit IndexMinPQ(std::size_t capacity)
        : capacity_(capacity),
          keys_(capacity),
          qp_(capacity, -1) {
        this->heap_.reserve(capacity);
    }

    bool empty() const {
        return this->heap_.empty();
    }

    std::size_t size() const {
        return this->heap_.size();
    }

    bool contains(int index) const {
        return index >= 0 &&
               static_cast<std::size_t>(index) < capacity_ &&
               qp_[index] != -1;
    }

    void insert(int index, const T& key) {
        if (index < 0 ||
            static_cast<std::size_t>(index) >= capacity_) {
            throw std::out_of_range("Invalid index");
        }

        if (contains(index)) {
            throw std::invalid_argument("Index already exists");
        }

        keys_[index] = key;
        this->heap_.push_back(index);
        qp_[index] = static_cast<int>(this->heap_.size() - 1);

        adjustUp(this->heap_.size() - 1);
    }

    int minIndex() const {
        if (empty()) {
            throw std::underflow_error("Priority queue is empty");
        }

        return this->heap_[0];
    }

    const T& minKey() const {
        if (empty()) {
            throw std::underflow_error("Priority queue is empty");
        }

        return keys_[this->heap_[0]];
    }

    int popMin() {
        if (empty()) {
            throw std::underflow_error("Priority queue is empty");
        }

        int minId = this->heap_[0];

        adjustSwapRootWithLast();

        this->heap_.pop_back();
        qp_[minId] = -1;

        if (!empty()) {
            adjustDown(0);
        }

        return minId;
    }

    void decreaseKey(int index, const T& newKey) {
        if (!contains(index)) {
            throw std::invalid_argument("Index does not exist");
        }

        if (newKey > keys_[index]) {
            throw std::invalid_argument("New key is greater than old key");
        }

        keys_[index] = newKey;
        adjustUp(static_cast<std::size_t>(qp_[index]));
    }

    const T& keyOf(int index) const {
        if (!contains(index)) {
            throw std::invalid_argument("Index does not exist");
        }

        return keys_[index];
    }

   void erase(int index) {
    if (!contains(index)) {
        throw std::invalid_argument("Index does not exist");
    }

    int pos = qp_[index];
    int last = static_cast<int>(this->heap_.size()) - 1;

    if (pos != last) {
        std::swap(this->heap_[pos], this->heap_[last]);

        qp_[this->heap_[pos]] = pos;
        qp_[this->heap_[last]] = last;
    }

    this->heap_.pop_back();
    qp_[index] = -1;

    if (pos < static_cast<int>(this->heap_.size())) {
        adjustDown(pos);
        adjustUp(pos);
    }
}
};

}
