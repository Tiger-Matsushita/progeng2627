#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

int main(int argc, char* argv[]) {
    std::ifstream infile;
    infile.open(argv[1]);

    if(!infile.is_open()) {
        std::cout << "istream open error" << std::endl;
        return EXIT_FAILURE;
    }

    std::string tmp;
    while(infile >> tmp) {
        std::cout << tmp << std::endl;
    }

    infile.close();

    return 0;
}