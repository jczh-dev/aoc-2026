#include <bits/stdc++.h>
using namespace std;

typedef long long int ll;
typedef pair<ll, ll> pl;

#define pb(i) push_back((i))
#define mp(i, j) make_pair((i), (j))

ll dr[] = {-1, 0, 1, 0};
ll dc[] = {0, 1, 0, -1};

vector<vector<ll>> bfs(vector<string>& v, ll r, ll c)
{
    int n = v.size(); int m = v[0].size();
    vector<vector<ll>> dist(n, vector<ll>(m, -1));

    queue<pl> q; q.push(mp(r, c)); dist[r][c] = 0;

    while(q.size() > 0){
        pl fro = q.front(); q.pop();
        ll cr = fro.first; ll cc = fro.second;

        for(int i = 0; i < 4; i++){
            ll nr = cr + dr[i];
            ll nc = cc + dc[i];

            if(nr >= 0 && nc >= 0 && nr < n && nc < m && dist[nr][nc] == -1 && v[nr][nc] != '#'){
                q.push(mp(nr, nc));
                dist[nr][nc] = dist[cr][cc] + 1;
            }
        }
    }

    return dist;
}


ll solve(vector<string>& v) {
    vector<pair<int, int>> robotPos, shelterPos;
    int n = v.size(); int m = v[0].size();

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            if(v[i][j] == '@') robotPos.pb(mp(i, j));
            else if(v[i][j] == 'S') shelterPos.pb(mp(i, j));
        }
    }

    assert(robotPos.size() <= shelterPos.size());

    map<vector<pair<int, int>>, ll> dist; 
    dist[robotPos] = 0;  

    queue<vector<pair<int, int>>> q;
    q.push(robotPos);

    while(q.size()) {
        vector<pair<int, int>> p = q.front(); q.pop();
        if(p == shelterPos || dist[p] >= 25){
            // found it
            break;
        }

        for(int i = 0; i < 4; i++){
            vector<pair<int, int>> cpy(p.begin(), p.end());
            for(int j = 0; j < cpy.size(); j++){
                int nr = cpy[j].first + dr[i];
                int nc = cpy[j].second + dc[i];

                if(nr >= 0 && nc >= 0 && nr < n && nc < m && v[nr][nc] != '#'){
                    cpy[j] = {nr, nc};
                }
            }
            if(!dist.count(cpy)){
                dist[cpy] = dist[p] + 1;
                q.push(cpy);
            }
        }

    }

    return dist[shelterPos];
}

int main() {
    ifstream file("input.txt");
    string line; vector<string> curr;
    ll ans = 1;

    while (getline(file, line)) {
        if(line == ""){
            ans *= solve(curr);
            curr.clear();
        }
        else{
            curr.pb(line);
        }
    }
    ans *= solve(curr);

    cout << ans << '\n';
}