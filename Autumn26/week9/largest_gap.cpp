#include <iostream>
#include <vector>
#include "binary_m.hpp"

int largest_gap(const std::vector<std::vector<int>>& matrix) {
    std::vector<int> expected;
    int cnt, largest = 0;
    for(int i = 0; i < matrix.size()-1; i++) {
        expected = matrix[i];
        next_binary(expected);
        cnt = 0;
        while(matrix[i+1] != expected) {
            cnt++;
            next_binary(expected);
        }
        if(largest < cnt) largest = cnt;
    }

    return largest;
}

int main() {
    std::vector<std::vector<int>> matrix = {
        {0, 0, 0, 1, 0},
        {0, 0, 0, 1, 1},
        {0, 0, 1, 1, 0},
        {0, 0, 1, 1, 1},
        {0, 1, 0, 1, 1},
        {0, 1, 1, 0, 0}
    };

    int gap = largest_gap(matrix);

    std::cout << "Largest gap: " << gap << std::endl;

    return 0;
}