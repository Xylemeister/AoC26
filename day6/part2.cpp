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

  struct Point {
    int x; 
    int y; 
  };

  queue<int> q;
  unordered_set<int> seen;
  vector<vector<int>> grid;
  int origin = 0;
  for (auto& a : adj){
    if (a.second.size() == 2){
      origin = a.first;
      break;
    }
  }

  grid.push_back({});
  grid[0].push_back(origin);
  int east = adj[origin][0];
  q.push(east);
  seen.insert(origin);

  while (!q.empty()){
    auto curr = q.front();
    q.pop();
    
    grid[0].push_back(curr);
    seen.insert(curr);

    for (auto& a : adj[curr]){
      if (seen.count(a)) continue;
      if (adj[a].size() == 4) continue;
      if ( adj[a].size() == 3){
        q.push(a);
      } else if (adj[a].size() == 2) {
        grid[0].push_back(a);
        seen.insert(a);
      }
    }

  }

  seen.clear();

  int south = adj[origin][1];
  q.push(south);
  seen.insert(origin);


  while (!q.empty()){
    auto curr = q.front();
    q.pop();
    
    grid.push_back(vector<int>(grid[0].size(), 0));
    grid[grid.size()-1][0] = curr;
    seen.insert(curr);

    for (auto& a: adj[curr]){
      if (seen.count(a)) continue;
      if (adj[a].size() == 4) continue;
      else if (adj[a].size() == 3) {
        q.push(a);
      } else if (adj[a].size() == 2){
        grid.push_back(vector<int>(grid[0].size(), 0));
        grid[grid.size()-1][0] = a;
        seen.insert(a);
      }
    }
  }
  seen.clear();

  for (int i = 1; i < grid.size(); i++){
    for (int j = 1; j < grid[0].size(); j++){
      int neighbor1 = grid[i][j-1]; 
      int neighbor2 = grid[i-1][j];
      int upper_left = grid[i-1][j-1];

      unordered_set<int> connected; 

      for (int r = 0; r < adj[neighbor1].size(); r++){
        
        connected.insert(adj[neighbor1][r]);
      }

      for (int w = 0; w < adj[neighbor2].size(); w++){
        if (connected.count(adj[neighbor2][w]) && adj[neighbor2][w] != upper_left){
          grid[i][j] = adj[neighbor2][w];
        }
      }
      if (grid[i][j] == 1 || grid[i][j] == 2 || grid[i][j] == 3 || grid[i][j] == 2026){
        std:: cout << grid[i][j] << " " << i << " " << j << std::endl;
      }
    }
  }
  
  
}
