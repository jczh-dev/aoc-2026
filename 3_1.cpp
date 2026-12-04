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

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            int bi = i + 1;
            int bj = j + 1;
            while(bi < n && bj < m){
                ans += (grid[i][j] == '#' && grid[i][bj] == '#' && grid[bi][j] == '#' && grid[bi][bj] == '#');
                bi++; bj++;
            }
        }
    }

    cout << ans << '\n';
}