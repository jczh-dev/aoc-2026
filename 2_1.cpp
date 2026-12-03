#include <bits/stdc++.h>
using namespace std;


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
        char curr = 'r';
        for(char c : line) {
            int p1 = mp[curr];
            int p2 = mp[c] + 6;

            int add = (p2 - p1) % 6;
            if(add == 0) add = 6;
            ans += add;

            curr = c;
        }
    }

    cout << ans << '\n';
}