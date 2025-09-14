#include "cache.hpp"
#include "DequeWithLookup.hpp"
#include <iostream>
#include <algorithm>

ideal_cache_t::ideal_cache_t(size_t cache_size, size_t requests_size)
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

int ideal_cache_t::add(int elem) {
    if (data_.size() >= CACHE_MAX_SIZE_) {
        return -1;
    }
    size_t index = data_.size();
    data_.push_back(elem);
    hash_tab_[elem] = static_cast<int>(index);
    return static_cast<int>(index);
}

int ideal_cache_t::remove(int elem) {
    auto it = hash_tab_.find(elem);
    if (it == hash_tab_.end()) {
        return -1;
    }
    int index = it->second;
    remove_at(index);
    return index;
}

void ideal_cache_t::remove_at(int index) {
    if (index < 0 || index >= static_cast<int>(data_.size())) {
        return;
    }
    int removed_elem = data_[index];
    std::cout << "REMOVE elem " << removed_elem << " in pos " << index << "\n";

    if (static_cast<size_t>(index) != data_.size() - 1) {
        data_[index] = std::move(data_.back());
        hash_tab_[data_[index]] = index;
    }
    data_.pop_back();
    hash_tab_.erase(removed_elem);
}

int ideal_cache_t::request_elem(int elem) {
    auto it = hash_tab_.find(elem);
    if (it == hash_tab_.end()) {
        int replaced_ind = replace(elem);
        std::cout << "CACHE MISS! (element requested: " << elem << ")\n";
        ++request_ind;
        return -1;
    } else {
        std::cout << "CACHE HIT: elem " << it->first << " in pos " << it->second << "\n";
        ++request_ind;
        return it->second;
    }
}

int ideal_cache_t::replace(int new_elem) {
    int replace_ind = get_ind_for_replace(new_elem);
    std::cout << "replace index: " << replace_ind << "\n";
    if (replace_ind == -1) {
        return -1;
    } else {
        remove_at(replace_ind);
        return add(new_elem);
    }
}

int ideal_cache_t::get_ind_for_replace(int new_elem) {
    std::cout << "GET IND FOR REPLACE: " << new_elem << "\n";
    if (data_.size() < CACHE_MAX_SIZE_) {
        return static_cast<int>(data_.size());
    }
    int replace_ind = 0;
    std::uint32_t max_first_meet = -1;
    std::uint32_t new_elem_first_meet = elem_first_meet(new_elem);
    std::cout << "elem: " << new_elem << "; first meet: " << new_elem_first_meet << "\n";
    if (new_elem_first_meet == -1) {
        return -1;
    }
    for (size_t elem_ind = 0; elem_ind < data_.size(); ++elem_ind) {
        std::uint32_t current_first_meet = elem_first_meet(data_[elem_ind]);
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

std::uint32_t ideal_cache_t::elem_first_meet(int elem) {
    for (int i = request_ind + 1; i < static_cast<int>(request_data_.size()); ++i) {
        if (request_data_[i] == elem) {
            return i;
        }
    }
    return -1;
}

int ideal_cache_t::get_index(int elem) const {
    auto it = hash_tab_.find(elem);
    return (it != hash_tab_.end()) ? it->second : -1;
}

size_t ideal_cache_t::size() const {
    return data_.size();
}

bool ideal_cache_t::empty() const {
    return data_.empty();
}

void ideal_cache_t::set_request_data(const std::vector<int>& requests) {
    request_data_ = requests;
    request_ind = 0;
}

void ideal_cache_t::advance_request() {
    if (request_ind < request_data_.size() - 1) {
        ++request_ind;
    }
}

int ideal_cache_t::current_request() const {
    return (request_ind < request_data_.size()) ? request_data_[request_ind] : -1;
}


// ARC CACHE ####################################################################################################################

ARC_cache_t::ARC_cache_t(size_t cache_L1_queue_size, size_t cache_L2_queue_size)
    : CACHE_L1_QUEUE_SIZE_(cache_L1_queue_size)
    , CACHE_L2_QUEUE_SIZE_(cache_L2_queue_size)
{
    std::cout << "ARC cache created with\n"
              << "L1 queue size: " << cache_L1_queue_size << "\n"
              << "L2 queue size: " << cache_L2_queue_size << "\n";
}

bool ARC_cache_t::request_elem(int elem) {
    if (is_elem_in_L1Q(elem)) {
        if (not is_elem_in_L2Q(elem)) {
            L2queue_.force_push_front(elem);
        }
        return true;
    } else {
        if (is_elem_in_L2Q(elem)) {
            return true;
        }
    }
    // cache miss
    L1queue_.force_push_front(elem);
    return false;
}

bool ARC_cache_t::is_elem_in_L1Q(int elem) {
    return L1queue_.contains(elem);
}

bool ARC_cache_t::is_elem_in_L2Q(int elem) {
    return L2queue_.contains(elem);
}

