#include <iostream>
#include <vector>
#include "catalan.hpp"
#include <fstream>
#include <cstdlib>
//#include <cctype>
#include <string>
#include <iomanip>

int count_operators(std::string s) {
    int sum = 0;
    for(int i = 0; i < s.size(); i++) {
        //if(!isdigit(s[i])) sum++;
        if(!(s[i]-48 >= 0 && s[i]-48 <= 9)) sum++;
    }
    return sum;
}

int main() {
    std::ifstream infile;
    infile.open("expressions.txt");

    if(!infile.is_open()) {
        std::cout << "infile error" << std::endl;
        return EXIT_FAILURE;
    }

    std::ofstream outfile;
    outfile.open("expression_counts.txt");

    if(!outfile.is_open()) {
        std::cout << "outfile error" << std::endl;
        return EXIT_FAILURE;
    }

    std::string tmp;
    int num_op;
    outfile << std::left;
    while(infile >> tmp) {
        num_op = count_operators(tmp);
        //outfile << tmp << "\t" << catalan_numbers(num_op)[num_op] << std::endl;
        outfile << std::setw(20) << tmp << catalan_numbers(num_op)[num_op] << std::endl;
        // setw(20) sets the minimum width of the next output field to 20 characters.
        // left aligns the text to the left, padding the remaining width with spaces.
        // right aligns text to the right (the default).
    }
    
    infile.close();
    outfile.close();

    return 0;
}