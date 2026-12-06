#include <iostream>
#include "sort.hpp"

int main() {
    int arr_len = 5;
    int array[] = {1, 3, 2, 4, 2147483647};
    std::cout << "Sorting\n";
    compiler_sort(array, arr_len);
    std::cout << "Sorted\n";
    for(int i = 0; i < arr_len; ++i) {
        std::cout << array[i] << "\n";
    }
    return 0;
}
