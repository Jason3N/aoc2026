#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <set>

using namespace std;

int detectSquares(vector<vector<char>>& tree) {
    if (tree.empty() || tree[0].empty()) {
        return 0;
    }

    // Each entry is the sorted list of the square's four corners.
    // Using a set prevents the same square from being counted multiple times.
    set<vector<pair<int, int>>> squares;
    // how would you detect a tree, well, you could brute force and just detect based on
    // t-left corner and seeing if the top right corner has 
    // a) a corresponding t-left corner and then check if that t-left corner has a b-left corner
    // that also has a correspoding b-right corner, you have to check if that t-left corner has same x
    for(int r = 0; r < tree.size(); r++) {
        for(int c = 0; c < tree[0].size(); c++) {
            // if we see a tree, we should look for a tree now on the bottom right and bottom left
            if(tree[r][c] == '#') {
                for(int size = 1; size < tree.size(); size++) {
                    // check bounds
                    if(r + size < tree.size() && c + size < tree[0].size()) {
                        if(tree[r][c + size] == '#' && tree[r + size][c] == '#' && tree[r + size][c + size] == '#') {
                            vector<pair<int, int>> corners = {
                                {r, c},
                                {r, c + size},
                                {r + size, c},
                                {r + size, c + size}
                            };
                            sort(corners.begin(), corners.end());
                            squares.insert(corners);
                        }
                    }
                }
                // check for rotated squares
                for(int r_rotation = 0; r_rotation < tree.size(); r_rotation++) {
                    for(int c_rotation = 0; c_rotation < tree[0].size(); c_rotation++) {
                        // Zero-length and axis-aligned squares are handled above.
                        if (r_rotation == 0 || c_rotation == 0) {
                            continue;
                        }

                        if (r + r_rotation >= 0 &&
                            r + r_rotation < tree.size() &&
                            c + c_rotation >= 0 &&
                            c + c_rotation < tree[0].size() &&
                            r - c_rotation >= 0 &&
                            r - c_rotation < tree.size() &&
                            c + r_rotation >= 0 &&
                            c + r_rotation < tree[0].size() &&
                            r + r_rotation - c_rotation >= 0 &&
                            r + r_rotation - c_rotation < tree.size() &&
                            c + c_rotation + r_rotation >= 0 &&
                            c + c_rotation + r_rotation < tree[0].size()) {
                            if (tree[r + r_rotation][c + c_rotation] == '#' &&
                                tree[r - c_rotation][c + r_rotation] == '#' &&
                                tree[r + r_rotation - c_rotation][c + c_rotation + r_rotation] == '#') {
                                vector<pair<int, int>> corners = {
                                    {r, c},
                                    {r + r_rotation, c + c_rotation},
                                    {r - c_rotation, c + r_rotation},
                                    {r + r_rotation - c_rotation, c + c_rotation + r_rotation}
                                };
                                sort(corners.begin(), corners.end());
                                squares.insert(corners);
                            }
                        }
                    }
                }
            }
        }
    }
    cout << squares.size();
    return squares.size();
}

int main() {
    int ans = 0;
    // get input of the trees as a 2d matrix
    vector<vector<char>> tree;
    ifstream file("input.txt");
    string line;
    while (getline(file, line)) {
        tree.push_back(vector<char>(line.begin(), line.end()));
    }
    ans = detectSquares(tree);
}
