


#include <bits/stdc++.h>
using namespace std;


std::vector<std::string> decompose(std::string input){
    vector<string> res; 
    string  curr = "";


    for (int i = 0; i < input.size(); i++){
        if (std::isspace(input[i]) || input[i] == ','){
            res.push_back(curr);
            curr = "";
        } else {       
        curr.push_back(input[i]);
        }
    }
    res.push_back(curr);


    return res;
}

int convert(std::string input){
    string res = "";

    for (int i = 1; i < input.size(); i++){
        res.push_back(input[i]);
    }

    int out = stoi(res);

    return (input[0] == '-') ? (-1 * out) : out;
}
struct Coordinate { 
    int x;
    int y;
};

std::unordered_map<string, vector<string>> db;


Coordinate query(std::string& key){
    auto& instruction = db[key];

    if (instruction[2] == "at"){
        return {stoi(instruction[3]), stoi(instruction[4])};
    } else if (instruction[4] == "from"){
        auto from = query(instruction[5]);
        
        string first = instruction[2];
        string second = instruction[3];

        auto dx = convert(first);
        auto dy = convert(second);


        from.x += dx; 
        from.y += dy;

        return {from.x , from.y};
    } else if (instruction[2] == "between"){
        auto first = query(instruction[3]);
        auto second = query(instruction[5]);

        return {(first.x  + second.x)/2 , (first.y + second.y)/2};
    }
    for (auto& a: instruction){
        std::cout<< a << " ";
    }
    cout << endl;
}

int main (){

    std::string line;
    std::ifstream file("input.txt");

    while (getline(file, line)){
        auto decomp = decompose(line);

        db[decomp[0]] = decomp;

    }

    std::string target = "X";
    auto res = query(target);

    std:: cout << res.x << " " << res.y << std::endl;



}