#include <iostream>
#include <vector>
#include "cache.hpp"

int main() {

    int requests_count = 0;
    std::cin >> requests_count;
    size_t cache_size = 4;
    ideal_cache_t my_cache(cache_size, requests_count);
    std::vector<int> requests_data(requests_count);

    for (int data_ind=0; data_ind< requests_count; data_ind++) {
        std::cin >> requests_data[data_ind];
    }
    my_cache.set_request_data(requests_data);

    std::vector<int> cache_hits_vector(requests_count);
    size_t cache_hit_count = 0;
    for (int elem_ind=0; elem_ind<requests_count; elem_ind++) {
        int hit_state = my_cache.request_elem(requests_data[elem_ind]);
        if (hit_state == -1) {
            cache_hits_vector[elem_ind] = 0;
        } else {
            cache_hits_vector[elem_ind] = 1;
            ++cache_hit_count;
        }
    }
    for (int elem_ind=0; elem_ind<cache_hits_vector.size(); elem_ind++) {
        std::cout << cache_hits_vector[elem_ind] << " ";
    }
    std::cout   << "\n"
                << "cache hits count:" << cache_hit_count <<"\n";

    return 0;
}
