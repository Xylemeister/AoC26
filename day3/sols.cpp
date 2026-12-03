

#include <fstream>
#include <vector>
#include <iostream>
#include <set>

int main () {

    std::ifstream input_file("input.txt");
    std::string line;
    std::vector<std::string> forest;

    int cnt = 0;

    while (getline(input_file, line)){
        forest.push_back(line);
    }

    std::vector<std::pair<int,int>> tree;

    for (int i = 0; i < forest.size(); i++){
        for (int j = 0; j < forest[i].size();j++){
            if (forest[i][j] == '#'){
                tree.push_back({i, j});
            }
        }
    }

    std::set<std::pair<int,int>> seen(tree.begin(), tree.end());

    for (int i = 0; i < tree.size(); i++){
        auto first_tree = tree[i];
        int x1 = first_tree.first;
        int y1 = first_tree.second;
        for (int j = i + 1; j < tree.size(); j++){
            auto sec_tree = tree[j];
            int x2 = sec_tree.first;
            int y2 = sec_tree.second;

            int dx = x2 - x1;
            int dy = y2 - y1;

            if (seen.count({x2-dy,y2+dx}) && seen.count({x1-dy, y1 + dx})){
                cnt++;
            }

            if (seen.count({x2 + dy, y2 - dx}) && seen.count({x1 + dy, y1-dx})){
                cnt++;
            }

        }
    }

    std::cout << cnt/4 << std::endl;


}