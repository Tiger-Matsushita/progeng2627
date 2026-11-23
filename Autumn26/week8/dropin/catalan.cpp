#include <iostream>
#include <vector>

std::vector<unsigned long> catalan_numbers(int n) {
    std::vector<unsigned long> out;

    out.push_back(1);
    unsigned long sum;
    for(int i = 1; i <= n; i++) {
        sum = 0;
        for(int j = 0; j < i; j++) {
            sum += out[j] * out[i-1-j];
        }
        out.push_back(sum);
    }

    return out;
}

int main() {
    int n;

    std::cout << "Enter n: ";
    std::cin >> n;

    std::vector<unsigned long> numbers = catalan_numbers(n);

    for (int i = 0; i < numbers.size(); i++) {
        std::cout << "C" << i << " = " << numbers[i] << std::endl;
    }

    return 0;
}