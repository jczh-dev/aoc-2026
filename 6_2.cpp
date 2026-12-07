#include <bits/stdc++.h>
using namespace std;
#define mp(i, j) make_pair((i), (j))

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

pair<int, int> getLoc(int d1, int d2, int d3) {
    pair<int, int> ans;
    int cnt = 0;

    for(int i = -2000; i <= 2000; i++){
        for(int j = -2000; j <= 2000; j++){
            int cd1 = abs(47 - i) + abs(30 - j);
            int cd2 = abs(29 - i) + abs(59 - j);
            int cd3 = abs(56 - i) + abs(35 - j);
            if(cd1 == d1 && cd2 == d2 && cd3 == d3){
                ans = make_pair(i, j);
                cnt++;
            }
        }
    }


    return ans;
}

map<int, int> bfs(map<int, vector<int>>& adj, int src) {
    queue<int> q; map<int, int> dist;
    q.push(src); dist[src] = 0;

    while(q.size() > 0){
        int v = q.front(); q.pop();
        for(auto it: adj[v]){
            if(!dist.count(it)){
                q.push(it); dist[it] = dist[v] + 1;
            }
        }
    }

    return dist;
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

    vector<int> corners;

    for(auto it : adj){
        if(it.second.size() == 2){
            corners.push_back(it.first);
        }
    }

    int sz = (sqrt(adj.size()));

    map<int, int> dists = bfs(adj, 1);
    map<int, int> dists2 = bfs(adj, 2);
    map<int, int> dists3 = bfs(adj, 3);

    vector<int> actual2 = {dists[2026], dists2[2026], dists3[2026]};
    sort(actual2.begin(), actual2.end());

    vector<int> cornerDists, cornerDists2, cornerDists3;
    for(int i = 0; i < 4; i++){
        cornerDists.push_back(dists[corners[i]]);
        cornerDists2.push_back(dists2[corners[i]]);
        cornerDists3.push_back(dists3[corners[i]]);
    }


    sort(cornerDists.begin(), cornerDists.end());
    sort(cornerDists2.begin(), cornerDists2.end());
    sort(cornerDists3.begin(), cornerDists3.end());

    vector<pair<int, int>> cornerLocs;

    for(int i = -100; i <= 100; i++){
        for(int j = -100; j <= 100; j++){
            // brute force bottom left
            vector<pair<int, int>> cl = {
                mp(i, j),
                mp(i + sz - 1, j),
                mp(i, j + sz - 1),
                mp(i + sz - 1, j + sz - 1)
            };

            vector<int> cd, cd2, cd3;

            for(auto it : cl){
                cd.push_back(abs(47 - it.first) + abs(30 - it.second));
                cd2.push_back(abs(29 - it.first) + abs(59 - it.second));
                cd3.push_back(abs(56 - it.first) + abs(35 - it.second));
            };

            sort(cd.begin(), cd.end());
            sort(cd2.begin(), cd2.end());
            sort(cd3.begin(), cd3.end());

            if(cd == cornerDists && cd2 == cornerDists2 && cd3 == cornerDists3) {
                cornerLocs = cl;
            }
        }
    }


    dists = bfs(adj, 2026);
    vector<int> actual;
    for(auto it : corners) {
        actual.push_back(dists[it]);
    }
    sort(actual.begin(), actual.end());


    for(int i = -100; i <= 100; i++){
        for(int j = -100; j <= 100; j++){
            vector<int> cd;
            for(auto it : cornerLocs){
                cd.push_back(abs(i - it.first) + abs(j - it.second));
            };

            vector<int> cd2;

            cd2.push_back(abs(47 - i) + abs(30 - j));
            cd2.push_back(abs(29 - i) + abs(59 - j));
            cd2.push_back(abs(56 - i) + abs(35 - j));

            sort(cd.begin(), cd.end());
            sort(cd2.begin(), cd2.end());

            if(cd == actual && cd2 == actual2){
                string s = to_string(i) + ',' + to_string(j);
                cout << s << '\n';
                break;
            }
        }
    }

}