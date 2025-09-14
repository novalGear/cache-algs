#pragma once
#include <iostream>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <cstdint>

class ideal_cache_t {
public:
    ideal_cache_t(size_t cache_size, size_t requests_size = 0)
        : CACHE_MAX_SIZE_(cache_size)
        , data_()
        , hash_tab_()
        , request_data_()
    {
        if (cache_size > 0) {
            data_.reserve(cache_size);
        }
        if (requests_size > 0) {
            request_data_.reserve(requests_size);
        }

        std::cout << "Ideal cache created with size " << cache_size
                  << ", requests capacity: " << requests_size << "\n";
    }

    /**
     * Add cache entry
     * @param elem Element to add
     *
     * @retval >=0 index in cache data vector where element was stored
     * @retval -1  cache is full
     */
    int add(int elem) {
        if (data_.size() >= CACHE_MAX_SIZE_) {
            return -1;
        }
        size_t index = data_.size();
        data_.push_back(elem);
        hash_tab_[elem] = static_cast<int>(index);
        return static_cast<int>(index);
    }

    /**
     * Remove element by value
     * @param elem Element to remove
     *
     * @retval >0 index of removed element in cache data vector
     * @retval -1 element is missing in cache
     */
    int remove(int elem) {
        auto it = hash_tab_.find(elem);
        if (it == hash_tab_.end()) {
            return -1;
        }
        int index = it->second;
        remove_at(index);
        return index;
    }

    /**
     * Remove element by index. Swaps the removing element with last one before removing.
     * @param index index of element to remove
     */
    void remove_at(int index) {
        if (index < 0 || index >= static_cast<int>(data_.size())) {
            return;
        }
        int removed_elem = data_[index];
        std::cout << "REMOVE elem " << removed_elem << " in pos" << index << "\n";

        if (static_cast<size_t>(index) != data_.size() - 1) {
            data_[index] = std::move(data_.back());
            hash_tab_[data_[index]] = index;
        }
        data_.pop_back();
        hash_tab_.erase(removed_elem);
    }

    /**
     * Request of element in cache. Element will be searched in cache. If element not found,
     * there will be cache replacement.
     * @param  elem Element for request
     * @retval >=0 index of found element. Cache hit, element found
     * @retval -1  element is missing in cache. Cache miss
     */
    int request_elem(int elem) {
        auto it = hash_tab_.find(elem);
        if (it == hash_tab_.end()) {
            // CACHE_MISS
            int replaced_ind = replace(elem);
            std::cout << "CACHE MISS! (element requested: " << elem << ")\n";
            ++request_ind;
            return -1;
        } else {
            std::cout << "CACHE HIT: elem " << it->first << " in pos " << it->second << "\n";
            // CACHE_HIT
            ++request_ind;
            return it->second;
        }
    }

    /**
     * Replace element in cache with new_elem according to get_ind_for_replace
     * @param new_elem new element to store in cache
     * @retval >0 index of element that was replaced
     * @retval -1 no replacement - new_elem is considered not essential to store in cache
     */
    int replace(int new_elem) {
        int replace_ind = get_ind_for_replace(new_elem);
        std::cout << "replace index: " << replace_ind << "\n";
        if (replace_ind == -1) {
            return -1;
        } else {
            remove_at(replace_ind);
            return add(new_elem);
        }
    }

    /**
     * Get index of element to replace in cache. If cache is not full, returns index of free element.
     * Otherwise finds the element which will be encountered in request_data_ later than others.
     * If it is new_elem, we dont replace any.
     * @param new_elem new element to store in cache
     * @retval >0 index of element for replacement
     * @retval -1 dont replace any
     */
    int get_ind_for_replace(int new_elem) {
        std::cout << "GET IND FOR REPLACE: " << new_elem << "\n";
        if (data_.size() < CACHE_MAX_SIZE_) {
            return static_cast<int>(data_.size());
        }
        int replace_ind = 0;
        uint32_t max_first_meet = -1;
        uint32_t new_elem_first_meet = elem_first_meet(new_elem);
        std::cout << "elem: " << new_elem << "; first meet: " << new_elem_first_meet << "\n";
        if (new_elem_first_meet == -1) {
            return -1;
        }
        for (size_t elem_ind = 0; elem_ind < data_.size(); ++elem_ind) {
            uint32_t current_first_meet = elem_first_meet(data_[elem_ind]);
            std::cout << "elem: " << data_[elem_ind] << "; first meet: " << current_first_meet << "\n";
            if (current_first_meet > max_first_meet) {
                max_first_meet = current_first_meet;
                replace_ind = static_cast<int>(elem_ind);
            }
        }
        if (max_first_meet < new_elem_first_meet) {
            return -1;
        }
        return replace_ind;
    }

    /**
     * Find first future occurrence of elem in request_data_ after request_ind
     * @param elem element to search for
     * @retval index of first future occurrence, or -1 if not found
     */
    uint32_t elem_first_meet(int elem) {
        for (int i = request_ind + 1; i < static_cast<int>(request_data_.size()); ++i) {
            if (request_data_[i] == elem) {
                return i;
            }
        }
        return -1;
    }

    int get_index(int elem) const {
        auto it = hash_tab_.find(elem);
        return (it != hash_tab_.end()) ? it->second : -1;
    }

    size_t size() const { return data_.size(); }
    bool empty() const { return data_.empty(); }

    void set_request_data(const std::vector<int>& requests) {
        request_data_ = requests;
        request_ind = 0;
    }

    void advance_request() {
        if (request_ind < request_data_.size() - 1) {
            ++request_ind;
        }
    }

    int current_request() const {
        return (request_ind < request_data_.size()) ? request_data_[request_ind] : -1;
    }

private:
    size_t CACHE_MAX_SIZE_;                     // Max cache storage size
    std::unordered_map<int, int> hash_tab_;     // value -> index
    std::vector<int> data_;                     // Cache storage

    std::vector<int> request_data_;             // all requests
    size_t request_ind = 0;                     // index of current request
};
