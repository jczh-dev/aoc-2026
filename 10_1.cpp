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
    vector<pl> robotPos, shelterPos;
    int n = v.size(); int m = v[0].size();

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            if(v[i][j] == '@') robotPos.pb(mp(i, j));
            else if(v[i][j] == 'S') shelterPos.pb(mp(i, j));
        }
    }

    assert(robotPos.size() <= shelterPos.size());
    ll rs = robotPos.size(); ll ss = shelterPos.size();

    vector<vector<ll>> robotDistToShelters;
    for(int i = 0; i < rs; i++){
        vector<vector<ll>> dists = bfs(v, robotPos[i].first, robotPos[i].second);
        vector<ll> add(ss);
        for(int j = 0; j < ss; j++){
            add[j] = dists[shelterPos[j].first][shelterPos[j].second];
        }
        robotDistToShelters.pb(add);
        ll cntGood = 0;
        for(auto it : add){
            cntGood += (it >= 0);
        }
        assert(cntGood == 1);
    }


    ll PW = (1LL << ss);
    vector<vector<ll>> dp(rs, vector<ll>(PW, INT_MAX));

    for(int i = 0; i < rs; i++){
        for(ll j = 0; j < PW; j++){
            int ppcnt = __builtin_popcountll(j);
            if(ppcnt != (i + 1)) continue;


            for(int k = 0; k < ss; k++){
                ll pw = (1LL << k) & j;
                if(pw && robotDistToShelters[i][k] != -1){
                    // robot i sent to k-th shelter?
                    ll prevMask = j - pw;
                    dp[i][j] = min(dp[i][j], ((i == 0) ? 0 : dp[i-1][prevMask]) + robotDistToShelters[i][k]);
                }
            }
        }
    }


    ll ans = LONG_LONG_MAX;
    for(int i = 0; i < PW; i++){
        ans = min(ans, dp[rs-1][i]);
    }
    return ans;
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