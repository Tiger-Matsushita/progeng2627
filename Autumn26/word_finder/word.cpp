#include <iostream>
#include <vector>
#include <string>
//use substr(index, index + size) -> s[index, index+1, ..., index+size-1]

// Assume every input is valid.
// Only left -> right, top -> bottom
// grid will always be a rectangle
// Assume that for each word in words there will only be at most ONE occurrence that can be found in the grid.

void init_v(std::vector<std::vector<int>>& v, int r, int c) { //every element is initialised as 0
    std::vector<int> row;
    for(int i = 0; i < r; i++) {
        for(int j = 0; j < c; j++) {
            row.push_back(0);
        }
        v.push_back(row);
    }
};

std::vector<std::vector<int>> find_row(const std::vector<std::string>& grid, const std::vector<std::string>& words, std::vector<std::string>& appeared) {
    std::vector<std::vector<int>> out;
    init_v(out, grid.size(), grid[0].size());
    std::string row;
    for(int i = 0; i < grid.size(); i++) {
        row = grid[i];
        for(int j = 0; j < row.size(); j++) { //for each character in row
            for(int k = 0; k < words.size(); k++) { //for each word in words
                if(words[k].size() <= row.size() - j) { //preventing overflow
                    if(row.substr(j, words[k].size()) == words[k]) { //if substring of row is words[k]
                        for(int t = 0; t < words[k].size(); t++) { //for the next words[k].size() characters, the character appears as solution
                            out[i][j + t] = 1;
                        }

                        appeared.push_back(words[k]);
                    }
                }
            }
        }
    }

    return out;
}

std::string get_col(int c, const std::vector<std::string>& grid) {
    std::string out;
    for(int i = 0; i < grid.size(); i++) {
        out.push_back(grid[i][c]);
    }
    return out;
}

std::vector<std::vector<int>> find_col(const std::vector<std::string>& grid, const std::vector<std::string>& words, std::vector<std::string>& appeared) {
    std::vector<std::vector<int>> out;
    init_v(out, grid.size(), grid[0].size());
    std::string col;
    for(int i = 0; i < grid[0].size(); i++) {
        col = get_col(i, grid);
        for(int j = 0; j < col.size(); j++) {
            for(int k = 0; k < words.size(); k++) {
                if(words[k].size() <= col.size() - j) {
                    if(col.substr(j, words[k].size()) == words[k]) {
                        for(int t = 0; t < words[k].size(); t++) {
                            out[j + t][i] = 1;
                        }

                        appeared.push_back(words[k]);
                    }
                }
            }
        }
    }

    return out;
}

std::vector<std::vector<int>> merge_v(const std::vector<std::vector<int>> v1, const std::vector<std::vector<int>> v2) {
    std::vector<std::vector<int>> out;
    init_v(out, v1.size(), v1[0].size());
    for(int i = 0; i < v1.size(); i++) {
        for(int j = 0; j < v1[0].size(); j++) {
            if(v1[i][j] == 0 && v2[i][j] == 0) out[i][j] = 0;
            else out[i][j] = 1;
        }
    }

    return out;
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
) {
    std::vector<std::string> appeared;

    std::vector<std::vector<int>> row_result = find_row(grid, words, appeared);
    std::vector<std::vector<int>> col_result = find_col(grid, words, appeared);

    std::vector<std::vector<int>> result = merge_v(row_result, col_result);

    std::string row;
    for(int i = 0; i < grid.size(); i++) {
        row.clear();
        for(int j = 0; j < grid[0].size(); j++) {
            if(result[i][j] == 0) row.push_back('#');
            else row.push_back(grid[i][j]);
        }
        solution.push_back(row);
    }

    bool found;
    for(int i = 0; i < words.size(); i++) {
        found = false;
        for(int j = 0; j < appeared.size(); j++) {
            if(words[i] == appeared[j]) found = true;
        }
        if(!found) not_found.push_back(words[i]);
    }
}

int main(){

    /*
    std::vector<std::string> grid = {
        "zapplexyzwxbotyz"
    };

    std::vector<std::string> words = {"bot", "apple"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#####bot##"
    };

    std::vector<std::string> expected_not_found;
    */
    
    /*
    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};
    */

    std::vector<std::string> grid = {
        "xapplemone",
        "dzeazkgeer",
        "zwazzbxxon",
        "dxnqzoyani",
        "qyueytpwtl",
        "pythtygfol"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon", "lemon", "neon", "tiger", "onto"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#applemon#",
        "##e#####e#",
        "##a##b##o#",
        "##n##o##n#",
        "##u##t##t#",
        "##t#####o#"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon", "tiger"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}