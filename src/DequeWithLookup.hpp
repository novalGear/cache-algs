#pragma once
#include <deque>
#include <unordered_set>
#include <iostream>

class DequeWithLookup {
private:
    std::deque<int> dq;
    std::unordered_set<int> seen;
    size_t MAX_SIZE_;

public:
    void push_front(int elem) {
        if (seen.find(elem) == seen.end()) {
            dq.push_front(elem);
            seen.insert(elem);
        }
    }

    void push_back(int elem) {
        if (seen.find(elem) == seen.end()) {
            dq.push_back(elem);
            seen.insert(elem);
        }
    }

    void pop_front() {
        if (!dq.empty()) {
            int elem = dq.front();
            dq.pop_front();
            seen.erase(elem);
        }
    }

    void pop_back() {
        if (!dq.empty()) {
            int elem = dq.back();
            dq.pop_back();
            seen.erase(elem);
        }
    }

    bool contains(int elem) const {
        return seen.find(elem) != seen.end();
    }

    void force_push_front(int elem) {
        if (dq.size() == MAX_SIZE_) {
            dq.pop_back();
        }
        dq.push_front(elem);
    }

    size_t size() const { return dq.size(); }
    bool empty() const { return dq.empty(); }

    int front() const { return dq.front(); }
    int back() const { return dq.back(); }
};
