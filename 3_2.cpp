#include <bits/stdc++.h>
using namespace std;


int main() {
    ifstream file("input.txt");
    vector<string> grid;
    string line; 

    while (getline(file, line)) {
        grid.push_back(line);
    }

    int n = grid.size(); int m = grid[0].size(); int ans = 0;

    vector<pair<int, int>> t;

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            if(grid[i][j] == '#'){
                t.push_back(make_pair(i, j));
            }
        }
    }

    sort(t.begin(), t.end());

    for(int i = 0; i < t.size(); i++){
        for(int j = i + 1; j < t.size(); j++){
            int r1 = t[i].first; int c1 = t[i].second;
            int r2 = t[j].first; int c2 = t[j].second;

            if(r2 >= r1 && c1 >= c2){
                int vd = r2 - r1;
                int hd = c2 - c1;

                int r3 = r1 - hd; int c3 = c1 + vd;
                int r4 = r2 - hd; int c4 = c2 + vd;

                bool ok = true;
                ok &= (r3 >= 0 && r3 < n && c3 >= 0 && c3 < m && grid[r3][c3] == '#');
                ok &= (r4 >= 0 && r4 < n && c4 >= 0 && c4 < m && grid[r4][c4] == '#');
                ans += ok;
            }
        }
    }

    cout << ans << '\n';
}