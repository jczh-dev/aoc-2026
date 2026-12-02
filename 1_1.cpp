#include <bits/stdc++.h>
using namespace std;

int main() {
    ifstream file("input.txt");
    string line;

    map<int, int> cnts;
    while (getline(file, line)) {
        int v = stoi(line);
        cnts[v]++;
        cout << line << endl;
    }

    vector<pair<int, int>> v;
    for(auto it : cnts){
        v.push_back(make_pair(it.second, it.first));
    }

    sort(v.begin(), v.end()); reverse(v.begin(), v.end());
    int v1 = v[2].second;
    int v2 = v[1].second;
    int v3 = v[0].second;

    cout << (v1 * v2 * v3) << '\n';

    file.close();

    return 0;
}