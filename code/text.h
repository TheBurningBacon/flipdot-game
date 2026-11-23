//text.h
#pragma once
#include <vector>

using namespace std;

using Color = std::variant<
    std::tuple<int, int, int>,
    std::tuple<int, int, int, int>
>;

vector<vector<int>> get_letter(char c) {
    //3x5
    //returns binary pixels
    if (c=='A') {
        /*
         # 
        # #
        ###
        # #
        # #
        */
        return {{0,1,1,1,1},{1,0,1,0,0,0},{0,1,1,1,1}};
    }
    if (c=='B') {
        /*
        ##
        # #
        ##
        # #
        ##
        */
       return {{1,1,1,1,1},{1,0,1,0,1},{0,1,0,1,0}};
    }
    if (c=='C') {
        /*
         ##
        #
        #
        #
         ##
        */
       return {{0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1}};
    }
    if (c == 'D') {
        return {{1,1,1,1,1},{1,0,0,0,1},{0,1,1,1,0}};
    }
    if (c == 'E') {
        return {{1,1,1,1,1},{1,0,1,0,1},{1,0,0,0,1}};
    }
    if (c == 'F') {
        return {{1,1,1,1,1},{1,0,1,0,0},{1,0,0,0,0}};
    }
    if (c == 'G') {
        return {{0,1,1,1,0},{1,0,0,0,1},{1,0,1,1,1}};
    }
    if (c == 'H') {
        return {{1,1,1,1,1},{0,0,1,0,0},{1,1,1,1,1}};
    }
    if (c == 'I') {
        return {{1,0,0,0,1},{1,1,1,1,1},{1,0,0,0,1}};
    }
    if (c == 'J') {
        return {{0,0,0,1,0},{1,0,0,0,1},{0,1,1,1,0}};
    }
    if (c == 'K') {
        return {{1,1,1,1,1},{0,0,1,0,0},{1,1,0,1,1}};
    }
    if (c == 'L') {
        return {{1,1,1,1,1},{0,0,0,0,1},{0,0,0,0,1}};
    }
    if (c == 'M') {
        return {{1,1,1,1,1},{0,1,1,0,0},{1,1,1,1,1}};
    }
    if (c == 'N') {
        return {{1,1,1,1,1},{0,1,1,1,0},{1,1,1,1,1}};
    }
    if (c == 'O') {
        return {{0,1,1,1,0},{1,0,0,0,1},{0,1,1,1,0}};
    }
    if (c == 'P') {
        return {{1,1,1,1,1},{1,0,1,0,0},{0,1,0,0,0}};
    }
    if (c == 'Q') {
        return {{0,1,1,1,0},{1,0,0,1,1},{0,1,1,1,1}};
    }
    if (c == 'R') {
        return {{1,1,1,1,1},{1,0,1,0,0},{0,1,0,1,1}};
    }
    if (c == 'S') {
        return {{0,1,0,0,1},{1,0,1,0,1},{1,0,0,1,0}};
    }
    if (c == 'T') {
        return {{1,0,0,0,0},{1,1,1,1,1},{1,0,0,0,0}};
    }
    if (c == 'U') {
        return {{1,1,1,1,1},{0,0,0,0,1},{1,1,1,1,1}};
    }
    if (c == 'V') {
        return {{1,1,1,1,0},{0,0,0,0,1},{1,1,1,1,0}};
    }
    if (c == 'W') {
        return {{1,1,1,1,1},{0,0,0,1,1},{1,1,1,1,1}};
    }
    if (c == 'X') {
        return {{1,1,0,1,1},{0,0,1,0,0},{1,1,0,1,1}};
    }
    if (c == 'Y') {
        return {{1,1,0,0,0},{0,0,1,1,1},{1,1,0,0,0}};
    }
    if (c == 'Z') {
        return {{1,1,0,0,1},{1,0,1,0,1},{1,0,0,1,1}};
    }

    return {};
}

vector<vector<Color>> convert_letter(vector<vector<int>> letter,Color color) {
    vector<vector<Color>> new_letter;
    for (int x=0;x<(int)letter.size();x++) {
        vector<Color> row;
        for (int y=0; y<(int)letter[x].size();y++) {
            if (letter[x][y]==0) {
                row.push_back(tuple<int,int,int,int>(0,0,0,0));
            }
        }
        new_letter.push_back(row);
    }
}
