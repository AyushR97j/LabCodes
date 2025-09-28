#include <iostream>

using namespace std;
#include<bits/stdc++.h>

#include<unordered_map>

#include<map>

int boss = 0;

map < int, int > eb;
map < int, vector < int >> be;
map < int, int > age;
map < int, char > secret;
vector < int > v;
map < int, int > yo;
map < int, int > dep;


// void depth() {

//     for (int i = 0; i < v.size(); i++) {
//         int d = 0;
//         int par, ch;
//         par = eb[v[i]];
//         ch = v[i];
//         while (par != ch) {
//             d += 1;
//             ch = par;
//             par = eb[par];
//         }
//         yo[v[i]] = d;
//         cout<<v[i]<<" "<<d<<endl;
//     }

//     for (auto i: yo) {
//         cout << i.second << " ";
//     }
//     cout << endl;
// }

void depth(int i, int currDepth) {
    dep[i] = currDepth;
    for (int j = 0; j < be[i].size(); j++) {
        if (be[i][j] == i) continue;
        depth(be[i][j], currDepth + 1);
    }
    return;
}

vector < double > avgV;

pair < int, int > avg1(int i) {

    if (be[i].size() == 0) {
        avgV.push_back(age[i]);
        return {age[i], 1};
    }

    if      ((be[i].size() == 1) && (be[i][0] == i)) {
        avgV.push_back(age[i]);
        return {age[i], 1};
    }


    pair < int,
        int > p;
    int curr = age[i];
    int count = 1;
    for (int j = 0; j < be[i].size(); j++) {
        if (be[i][j] == i) continue;
        p = avg1(be[i][j]);
        curr += p.first;
        count += p.second;
    }

    avgV.push_back(double((double)curr / count));
    return {
        curr,
        count
    };
}

void sec(int i, string s) {
    
    // cout<<i<<endl;
    s+=secret[i];
    // cout<<s<<" ";
    cout<<s<<" ";
    for(int j = 0; j < be[i].size(); j++) {
        if(i == be[i][j]) continue;
        sec(be[i][j], s);
    }
    
}

int main() {

    while (1) {

        string s;
        getline(cin, s);

        if (s == "done") break;

        if (s == "depth") {
            depth(boss, 0);
            for (auto i: dep) {
                cout << i.second << " ";
            }
            cout << endl;
            string done;
            cin >> done;
            break;
        }
        if (s == "average") {
            avg1(boss);
            for (auto i: avgV) cout << i << " ";
            cout << endl;
        }
        if (s == "secret") {
            sec(boss, "");
            //cout<<be[1].size()<<endl;
        }

        int x1 = 0;
        int i = 0;
        while (s[i] != ' ') {
            x1 = x1 * 10 + s[i] - '0';
            i++;
        }
        i++;
        int x2 = 0;
        while (s[i] != ' ') {
            x2 = x2 * 10 + (s[i] - '0');
            i++;
        }
        i++;
        char c = s[i];
        i += 2;
        int x3 = 0;
        while (i < s.length()) {
            x3 = x3 * 10 + (s[i] - '0');
            i += 1;
        }
        if (x1 == x3) boss = x1;

        v.push_back(x1);
        be[x3].push_back(x1);
        eb[x1] = x3;
        age[x1] = x2;
        secret[x1] = c;


    }
}