#include <bits/stdc++.h>
using namespace std;


string rearrange(string& s) {
    string ans = "";
    map<char, int> mp;
    for(char c : s){
        mp[c]++;
    }

    string ss = "rvbgyo";
    for(auto it : ss){
        for(int i = 0; i < mp[it]; i++){
            ans += it;
        }
    }

    return ans;
}

int main() {
    ifstream file("input.txt");
    string line; long long ans = 0;

    map<char, int> mp;
    mp['r'] = 0;
    mp['o'] = 1;
    mp['y'] = 2;
    mp['g'] = 3;
    mp['b'] = 4;
    mp['v'] = 5;

    while (getline(file, line)) {

    }

    line = rearrange(line);

    char curr = 'r';
    for(char c : line) {
        int p1 = mp[curr];
        int p2 = mp[c] + 6;

        int add = (p2 - p1) % 6;
        if(add == 0) add = 6;
        ans += add;

        curr = c;
    }

    cout << ans << '\n';
}