#include <iostream>
#include "sort.hpp"

int main() {
    int arr_len = 6;
    int array[] = {55, 52, 100, 45, 65, 6};
    std::cout << "Sorting\n";
    recursive_sort(array, arr_len);
    std::cout << "Sorted\n";
    for(int i = 0; i < arr_len; ++i) {
        std::cout << array[i] << "\n";
    }
    return 0;
}
