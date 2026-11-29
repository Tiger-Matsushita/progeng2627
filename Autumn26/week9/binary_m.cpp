#include <iostream>
#include <vector>

void next_binary(std::vector<int>& v) {
    int cur, next;
    v[v.size() - 1]++;
    for(int i = v.size() - 1; i >= 0; i--) {
        cur = v[i] % 2, next = v[i] / 2;
        v[i] = cur;
        if(i - 1 >= 0) v[i-1] += next;
    }
}

bool rows_in_order(const std::vector<std::vector<int>> matrix, int& row) {
    std::vector<int> expected;
    for(int i = 0; i < matrix.size()-1; i++) {
        expected = matrix[i];
        next_binary(expected);
        if(matrix[i+1] != expected) {
            row = i+1;
            return false;
        }
    }
    return true;
}

int main() {
    /*std::vector<std::vector<int>> matrix = {
        {0, 1, 0, 1, 0},
        {0, 1, 0, 1, 1},
        {0, 1, 1, 0, 0},
        {0, 1, 1, 0, 1},
        {0, 1, 1, 1, 0},
        {0, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 1, 0}
    };*/

    /*
    std::vector<std::vector<int>> matrix = {
        {1, 0, 1},  // 5
        {1, 1, 0},  // 6
        {1, 1, 1},  // 7
        {0, 0, 0},  // 0 (overflow from 7 back to 0, still in order)
        {0, 0, 1},  // 1
        {0, 1, 1}   // 3 (expected 2, so this is not in order)
    };*/

    std::vector<std::vector<int>> matrix = {
        {1, 1, 0},  // 6
        {1, 1, 1},  // 7
        {0, 0, 0},  // 0 (overflow from 7 back to 0, still in order)
        {0, 0, 1},  // 1
        {0, 1, 0}   // 2
    };

    int row = -1;

    if (rows_in_order(matrix, row)) {
        std::cout << "Rows are in order" << std::endl;
    } else {
        std::cout << "Rows are not in order" << std::endl;
        std::cout << "First incorrect row: " << row << std::endl;
    }

    return 0;
}

/*
int main() {
    std::vector<int> number = {1, 0, 1, 1};

    next_binary(number);

    for (int i = 0; i < number.size(); i++) {
        std::cout << number[i];
    }

    std::cout << std::endl;

    return 0;
}
*/