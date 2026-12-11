#include <bits/stdc++.h>
using namespace std;
#define mp(i, j) make_pair((i), (j))

enum TYPE {
    AT,
    FROM,
    BETWEEN
};

struct info {
    TYPE type;
    string node;
    int v1;
    int v2;
    string s1;
    string s2;
};

struct info parseLine(string& s) {
    vector<string> tokens; string cs = "";
    for(int i = 0; i < s.length(); i++){
        if(s[i] == ' '){
            tokens.push_back(cs);
            cs = "";
        }
        else{
            cs += s[i];
        }
    }
    tokens.push_back(cs);

    TYPE type;
    for(auto it : tokens){
        if(it == "at") type = AT;
        else if(it == "from") type = FROM;
        else if(it == "between") type = BETWEEN;
    }

    struct info ans = {
        type : type,
        node : tokens[0]
    };

    if(type == AT){
        int comma = -1;
        for(int i = 0; i < tokens.back().size(); i++){
            if(tokens.back()[i] == ',') comma = i;
        }
        ans.v1 = stoi(tokens.back().substr(0, comma));
        ans.v2 = stoi(tokens.back().substr(comma + 1));
    }
    else if(type == FROM) {
        int comma = -1;
        for(int i = 0; i < tokens[2].size(); i++){
            if(tokens[2][i] == ',') comma = i;
        }
        ans.v1 = stoi(tokens[2].substr(0, comma));
        ans.v2 = stoi(tokens[2].substr(comma + 1));
        ans.s1 = tokens.back();
    }
    else{
        ans.s1 = tokens[3];
        ans.s2 = tokens[5];
    }

    return ans;
}


int main() {
    ifstream file("input.txt");
    string line; 

    vector<info> infos; set<string> nodes; nodes.insert("X");


    while (getline(file, line)) {
        infos.push_back(parseLine(line));
       
        if(infos.back().type == AT){
            nodes.insert(infos.back().node);
        }
        else if(infos.back().type == FROM){
            nodes.insert(infos.back().node);
            nodes.insert(infos.back().s1);
        }
        else{
            nodes.insert(infos.back().node);
            nodes.insert(infos.back().s1);
            nodes.insert(infos.back().s2);
        }
    }

    map<string, set<int>> relevant;
    map<string, pair<int, int>> locs;
    queue<string> q; int idx = 0;

    for(auto it : infos){
        if(it.type == AT && !locs.count(it.node)){
            locs[it.node] = make_pair(it.v1, it.v2);
            q.push(it.node);
        }

        if(it.type == FROM){
            relevant[it.node].insert(idx);
            relevant[it.s1].insert(idx);
        }
        else if(it.type == BETWEEN) {
            relevant[it.node].insert(idx);
            relevant[it.s1].insert(idx);
            relevant[it.s2].insert(idx);
        }

        idx++;
    }

    while(q.size()){
        string f = q.front(); q.pop();
        int xx = locs[f].first; int yy = locs[f].second;

        for(int infoIdx : relevant[f]) {
            struct info cs = infos[infoIdx];

            if(cs.type == BETWEEN) {
                if(locs.count(cs.node) && locs.count(cs.s1) && !locs.count(cs.s2)) {
                    pair<int, int> p1 = locs[cs.node];
                    pair<int, int> p2 = locs[cs.s1];

                    int dx = p1.first - p2.first;
                    int dy = p1.second - p2.second;

                    int x = p1.first + dx;
                    int y = p2.first + dy;

                    locs[cs.s2] = {x, y};
                    q.push(cs.s2);
                }
                else if(locs.count(cs.node) && locs.count(cs.s2) && !locs.count(cs.s1)){
                    pair<int, int> p1 = locs[cs.node];
                    pair<int, int> p2 = locs[cs.s2];

                    int dx = p2.first - p1.first;
                    int dy = p2.second - p1.second;

                    int x = p1.first - dx;
                    int y = p1.first - dy;

                    locs[cs.s1] = {x, y};
                    q.push(cs.s1);
                }
                else if(locs.count(cs.s1) && locs.count(cs.s2) && !locs.count(cs.node)) {
                    pair<int, int> p1 = locs[cs.s1];
                    pair<int, int> p2 = locs[cs.s2];

                    int x = (p1.first + p2.first) / 2;
                    int y = (p1.second + p2.second) / 2;

                    locs[cs.node] = {x, y};
                    q.push(cs.node);
                }
            }
            else if(cs.type == FROM) {
                // cs.node is X dist from s1
                if(f == cs.s1 && !locs.count(cs.node)) {
                    pair<int, int> l1 = locs[cs.s1];
                    int x = l1.first + cs.v1;
                    int y = l1.second + cs.v2;
                    locs[cs.node] = {x, y};
                    q.push(cs.node);
                }
                else if(f == cs.node && !locs.count(cs.s1)) {
                    string nxt = cs.s1;
                    int x = xx - (cs.v1);
                    int y = yy - (cs.v2);
                    locs[nxt] = {x, y};
                    q.push(nxt);
                }
            }
        
        }
    }

    cout << (locs["SHOVEL"].first) << "," << (locs["SHOVEL"].second) << '\n';
}