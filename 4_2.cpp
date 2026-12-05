#include <bits/stdc++.h>
using namespace std;


int main() {
    ifstream file("input.txt");
    string line; string actual = "";

    while (getline(file, line)) {
        actual += line;
    }


    int n = actual.length(); int best = n;

    for(int sz = 1; sz <= n; sz++){
        set<char> possible[sz];

        for(int j = 0; j < n; j++){
            int pidx = j % sz;
            char c = actual[j];
            if(c != '?'){
                possible[pidx].insert(c);
            }
        }

        bool ok = true;
        for(int j = 0; j < sz; j++){
            ok &= possible[j].size() <= 1;
        }

        if(ok){
            best = sz; break;
        }
    }


    cout << best << '\n';
}