#include<bits/stdc++.h>
using namespace std;

int main () {
  std::string line; 
  std::ifstream file("input.txt");
  
  unordered_map<int, vector<int>> adj;

  while (getline(file ,line)){
    string res = "";
    int key = 0;
    for (int i = 0; i < line.size(); i++){
      if (line[i] ==  '-'){
        key = stoi(res);
        res = "";
      } else if (line[i] == ',') {
        adj[key].push_back(stoi(res));
        adj[stoi(res)].push_back(key);
        res = "";
      } else {
        res.push_back(line[i]);
      }
    }

    adj[key].push_back(stoi(res));
    adj[stoi(res)].push_back(key);
  }

  queue<pair<int,int>> outer;
  unordered_set<int> seen;
  struct State {
    int point = 0;
    int degree = 0; 
  } state;

  for (const auto& a : adj){
    if (a.second.size() < 4){
      outer.push({a.first, 0});
      seen.insert(a.first);
    }
  }

  while (!outer.empty()){
    auto point = outer.front().first;
    auto degree = outer.front().second;
    outer.pop();

    if (degree > state.degree){
      state.degree = degree;
      state.point = point;
    }

    for (auto& a : adj[point]){
      if (seen.count(a)) continue; 
      outer.push({a, ++degree});
      seen.insert(a);
    }
  }

  std::cout << state.point << std::endl;

}
