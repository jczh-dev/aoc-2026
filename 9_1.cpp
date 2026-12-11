#include <bits/stdc++.h>
using namespace std;

typedef long long int ll;

int dr[] = {-1, 0, 1, 0};
int dc[] = {0, 1, 0, -1};

#define V 0
#define H 1
#define F 2
#define S 3
#define L 4
#define J 5

bool possible[150][150][6];
string s = "|-F7LJ";
ll cost[6] = {2, 3, 5, 7, 11, 13};


void mark(vector<string>& v, int r, int c) {
    int n = v.size(); int m = v[0].size();

    char curr = v[r][c];
    if(curr == '.') return;

    pair<int, int> left = {r, c-1};
    pair<int, int> right = {r, c+1};
    pair<int, int> up = {r-1, c};
    pair<int, int> down = {r+1, c};
    
    bool okLeft = (left.second >= 0);
    bool okRight = (right.second < m);
    bool okUp = (up.first >= 0);
    bool okDown = (down.first < n);

    bool blockedLeft = (curr == '|' || curr == 'F' || curr == 'L' || curr == '#');
    bool blockedRight = (curr == '|' || curr == '7' || curr == 'J' || curr == '#');
    bool blockedUp = (curr == '-' || curr == 'F' || curr == '7' || curr == '#');
    bool blockedDown = (curr == '-' || curr == 'L' || curr == 'J' || curr == '#');

    if(okLeft){
        if(blockedLeft) {
            possible[left.first][left.second][H] = false;
            possible[left.first][left.second][L] = false;
            possible[left.first][left.second][F] = false;
        }
        else{
            possible[left.first][left.second][V] = false;
            possible[left.first][left.second][S] = false;
            possible[left.first][left.second][J] = false;
        }
    }
    if(okRight){
        if(blockedRight) {
            possible[right.first][right.second][H] = false;
            possible[right.first][right.second][S] = false;
            possible[right.first][right.second][J] = false;
        }
        else{
            possible[right.first][right.second][V] = false;
            possible[right.first][right.second][F] = false;
            possible[right.first][right.second][L] = false;
        }
    }
    if(okUp){
        if(blockedUp) {
            possible[up.first][up.second][V] = false;
            possible[up.first][up.second][F] = false;
            possible[up.first][up.second][S] = false;

        }
        else{
            possible[up.first][up.second][H] = false;
            possible[up.first][up.second][L] = false;
            possible[up.first][up.second][J] = false;

        }
    }
    if(okDown){
        if(blockedDown) {
            possible[down.first][down.second][V] = false;
            possible[down.first][down.second][L] = false;
            possible[down.first][down.second][J] = false;
        }
        else{
            possible[down.first][down.second][H] = false;
            possible[down.first][down.second][F] = false;
            possible[down.first][down.second][S] = false;
        }
    }
}

char getCurr(int r, int c) {
    for(int i = 0; i < 6; i++){
        if(possible[r][c][i]) {
            return s[i];
        }
    }
    return 'a';
}

ll getPrice(char cc, int r, int c) {
    for(int i = 0; i < 6; i++){
        if(cc == s[i]) {
            return (1 + (r) + (1000 * c)) * cost[i];
        }
    }  
    assert(false);
}

int main() {
    ifstream file("input.txt");
    string line; vector<string> grid; 


    while (getline(file, line)) {
        grid.push_back(line);
    }

    int n = grid.size(); int m = grid[0].size();
    
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            for(int k = 0; k < 6; k++){
                possible[i][j][k] = true;
            }
        }
    }

    //make 0 and m-1 col bad
    for(int i = 0; i < n; i++){
        // iterate row,
        possible[i][0][H] = false;
        possible[i][0][S] = false;
        possible[i][0][J] = false;

        possible[i][m-1][H] = false;
        possible[i][m-1][F] = false;
        possible[i][m-1][L] = false;
    }

    // top bot bad
    for(int i = 0; i < m; i++){
        // iterate row,
        possible[0][i][V] = false;
        possible[0][i][L] = false;
        possible[0][i][J] = false;

        possible[n-1][i][V] = false;
        possible[n-1][i][S] = false;
        possible[n-1][i][F] = false;
    }



    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            mark(grid, i, j);
        }
    }

    while(true){
        bool found = false;
        for(int i = 0; i < n; i++){
            for(int j = 0; j < m; j++){
                if(grid[i][j] == '.' && count(possible[i][j], possible[i][j] + 6, true) == 1){
                    grid[i][j] = getCurr(i, j);
                    mark(grid, i, j);
                    found = true;
                }
            }
        }

        if(!found) break;
    }


    ll ans = 0;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            if(grid[i][j] != '.' && grid[i][j] != '#') {
                ans += getPrice(grid[i][j], i, j);
            }
        }
    }


    cout << ans << '\n';
}