#include <iostream>

//argc -> # of command lines; char* argv[] -> command line array of strings

int main(int argc, char* argv[]) {
    for(int i = 1; i < argc; i++) { //the ./ one has index 0
        std::cout << argv[i] << std::endl;
    }

    return 0;
}

//practice the terminal command lines.