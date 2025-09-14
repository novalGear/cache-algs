#pragma once
#include <vector>
#include <unordered_map>
#include <cstdint>

#include "DequeWithLookup.hpp"

class ideal_cache_t {
public:
    ideal_cache_t(size_t cache_size, size_t requests_size = 0);
    /**
     * Add cache entry
     * @param elem Element to add
     *
     * @retval >=0 index in cache data vector where element was stored
     * @retval -1  cache is full
     */
    int add(int elem);
    /**
     * Remove element by value
     * @param elem Element to remove
     *
     * @retval >0 index of removed element in cache data vector
     * @retval -1 element is missing in cache
     */
    int remove(int elem);
    /**
     * Remove element by index. Swaps the removing element with last one before removing.
     * @param index index of element to remove
     */
    void remove_at(int index);
    /**
     * Request of element in cache. Element will be searched in cache. If element not found,
     * there will be cache replacement.
     * @param  elem Element for request
     * @retval >=0 index of found element. Cache hit, element found
     * @retval -1  element is missing in cache. Cache miss
     */
    int request_elem(int elem);
    /**
     * Replace element in cache with new_elem according to get_ind_for_replace
     * @param new_elem new element to store in cache
     * @retval >0 index of element that was replaced
     * @retval -1 no replacement - new_elem is considered not essential to store in cache
     */
    int replace(int new_elem);
    /**
     * Get index of element to replace in cache. If cache is not full, returns index of free element.
     * Otherwise finds the element which will be encountered in request_data_ later than others.
     * If it is new_elem, we dont replace any.
     * @param new_elem new element to store in cache
     * @retval >0 index of element for replacement
     * @retval -1 dont replace any
     */
    int get_ind_for_replace(int new_elem);
    /**
     * Find first future occurrence of elem in request_data_ after request_ind
     * @param elem element to search for
     * @retval index of first future occurrence, or -1 if not found
     */
    std::uint32_t elem_first_meet(int elem);
    int get_index(int elem) const;

    size_t size() const;
    bool empty() const;

    void set_request_data(const std::vector<int>& requests);
    void advance_request();
    int current_request() const;

private:
    size_t CACHE_MAX_SIZE_;
    std::unordered_map<int, int> hash_tab_;
    std::vector<int> data_;

    std::vector<int> request_data_;
    size_t request_ind = 0;
};


class ARC_cache_t {
public:
    ARC_cache_t(size_t cache_L1_queue_size, size_t cache_L2_queue_size);

    bool request_elem(int elem);
    bool is_elem_in_L1Q(int elem);
    bool is_elem_in_L2Q(int elem);

private:
    size_t CACHE_L1_QUEUE_SIZE_;
    size_t CACHE_L2_QUEUE_SIZE_;
    DequeWithLookup L1queue_;
    DequeWithLookup L2queue_;
};
