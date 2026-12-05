#include <iostream>
#include "sort.hpp"

int main() {
    int arr_len = 6;
    int array[] = {1, 2, 3, 45, 5, 6};
    std::cout << "Sorting\n";
    ls_sort(array, arr_len);
    std::cout << "Sorted\n";
    for(int i = 0; i < arr_len; ++i) {
        std::cout << array[i] << "\n";
    }

    return 0;
}
