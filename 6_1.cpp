#include <bits/stdc++.h>
using namespace std;

pair<int, vector<int>> parseLine(string& s) {
    int dash = -1;
    for(int i = 0; i < s.length(); i++) {
        if(s[i] == '-') dash = i;
    }

    string v1 = s.substr(0, dash);
    int node = stoi(v1);
    vector<int> neighbors;

    string cs = "";

    for(int i = dash + 1; i < s.length(); i++){
        if(s[i] == ','){
            neighbors.push_back(stoi(cs));
            cs = "";
        }
        else{
            cs += s[i];
        }
    }
    neighbors.push_back(stoi(cs));

    return make_pair(node, neighbors);
}

int main() {
    ifstream file("input.txt");
    string line; map<int, vector<int>> adj;

    while (getline(file, line)) {
        pair<int, vector<int>> p = parseLine(line);
        for(auto it : p.second){
            adj[p.first].push_back(it);
            adj[it].push_back(p.first);
        }
    }

    queue<int> q; map<int, int> dist;
    for(auto it : adj){
        if(it.second.size() == 2){
            // corners
            q.push(it.first);
            dist[it.first] = 0;
        }
    }
    assert(q.size() == 4);

    while(q.size() > 0){
        int v = q.front(); q.pop();
        for(auto it: adj[v]){
            if(!dist.count(it)){
                q.push(it); dist[it] = dist[v] + 1;
            }
        }
    }

    pair<int, int> mx = {-1, -1};
    for(auto it : dist){
        mx = max(mx, make_pair(it.second, it.first));
    }

    cout << mx.second << '\n';
}