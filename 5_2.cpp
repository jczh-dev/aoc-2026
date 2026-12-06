#include <bits/stdc++.h>
using namespace std;

enum OP {
    APPEND,
    MULT,
    DIV,
    CONV,
    OCT,
    BACK
};

struct btn {
    OP op;
    int v1;
    int v2;
};

set<int> s;

int get(int old, btn * b) {
    int ans; OP o = b->op;

    if(o == APPEND) {
        if(old == 0) ans = b->v1;
        else{
            string s = to_string(old);
            s += (b->v1) + '0';
            ans = stoi(s);
        }
    }
    else if(o == MULT) {
        ans = old * (b->v1);
    }
    else if(o == DIV) {
        ans = old / (b->v1);
    }
    else if(o == CONV) {
        char c1 = (b->v1) + '0';
        char c2 = (b->v2) + '0';
        string s = to_string(old);
        for(int i = 0; i < s.length(); i++){
            if(s[i] == c1) s[i] = c2;
        }
        ans = stoi(s);
    }
    else if(o == OCT) {
        if(old == 0) return 0;

        string s = "";
        while(old > 0){
            s += ((old % 8) + '0');
            old /= 8;
        }
        reverse(s.begin(), s.end());
        ans = stoi(s);
    }
    else{
        if(old <= 9) return 0;
        else{
            string s = to_string(old);
            ans = stoi(s.substr(0, s.length() - 1));
        }
    }

    return ans;
}

void rec(vector<btn>& v, int curr, int used) {
    if(s.count(curr) || curr > 9999){
        return;
    }

    s.insert(curr);

    for(int i = 0; i < v.size(); i++){
        rec(v, get(curr, &v[i]), used + 1);
    }
}

btn parseSingle(string& s) {
    btn btn;

    if(s.length() == 1) {
        btn.op = APPEND;
        btn.v1 = (s[0] - '0');
    }
    else if(s[0] == '*'){
        btn.op = MULT;
        btn.v1 = (s[1] - '0');  
    }
    else if(s[0] == '/') {
        btn.op = DIV;
        btn.v1 = (s[1] - '0');  
    }
    else if(s[1] == '-' && s[2] == '>') {
        btn.op = CONV;
        btn.v1 = (s[0] - '0'); 
        btn.v2 = (s[3] - '0'); 
    }
    else if(s == "oct") {
        btn.op = OCT;
    }
    else{
        btn.op = BACK;
    }
    return btn;
}

vector<btn> parseLine(string& s) {
    string curr = ""; bool on = false;
    vector<btn> v;
    for(char c : s) {
        if(c == '['){
            on = true;
        }
        else if(c == ']') {
            on = false;
            v.push_back(parseSingle(curr));
            curr = "";
        }
        else{
            if(on) {
                curr += c;
            }
        }
    }
    return v;
}

int main() {
    ifstream file("input.txt");
    string line; int ans = 0;

    while (getline(file, line)) {

    }

    vector<btn> v = parseLine(line);

    rec(v, 0, 0);

    for(auto it : s) {
        ans += it;
    }

    cout << ans << '\n';
}