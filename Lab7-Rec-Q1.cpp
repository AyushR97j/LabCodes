//https://drive.google.com/drive/folders/1vZ-plmmHpvQs_SHHL3gq2dQijbtRLOpI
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
vector<vector<int>> forAvg;
unordered_map<int, int> avgForSec;
unordered_map<int, string> secForSec;

void depth(int i, int currDepth) {
    dep[i] = currDepth;
    for (int j = 0; j < be[i].size(); j++) {
        if (be[i][j] == i) continue;
        depth(be[i][j], currDepth + 1);
    }
    return;
}

// vector < double > avgV;

pair < int, int > avg1(int i, int cd) {

    if (be[i].size() == 0) {
        forAvg.push_back({cd, -i, age[i]});
        avgForSec[i] = age[i];
        return {age[i], 1};
    }

    if      ((be[i].size() == 1) && (be[i][0] == i)) {
        forAvg.push_back({cd, -i, age[i]});
        avgForSec[i] = age[i];
        return {age[i], 1};
    }


    pair < int,
        int > p;
    int curr = age[i];
    int count = 1;
    for (int j = 0; j < be[i].size(); j++) {
        if (be[i][j] == i) continue;
        p = avg1(be[i][j], cd+1);
        curr += p.first;
        count += p.second;
    }

    forAvg.push_back({cd, -i, curr / count});
    avgForSec[i] = curr/count;
    return {
        curr,
        count
    };
}

void sec(int i, string s) {
    
    // cout<<i<<endl;
    s+=secret[i];
    // cout<<s<<" ";
    //cout<<s<<" ";
    secForSec[i] = s;
    for(int j = 0; j < be[i].size(); j++) {
        if(i == be[i][j]) continue;
        sec(be[i][j], s);
    }
    
}

bool compa(int i, int j) {
    if(avgForSec[i] > avgForSec[j]) return true;
    if(avgForSec[i] < avgForSec[j]) return false;
    if(secForSec[i].length() < secForSec[j].length()) return true;
    if(secForSec[i].length() > secForSec[j].length()) return false;
    return i > j;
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
            avg1(boss, 0);
            sort(forAvg.begin(), forAvg.end());
            for (auto i: forAvg) cout << i[2] << " ";
            cout << endl;
        }
        if (s == "secret") {
            avg1(boss, 0);
            sec(boss, "");
            sort(v.begin(), v.end(), compa);
            //cout<<be[1].size()<<endl;
            for(auto i : v) {
                cout<<secForSec[i]<<" ";
            }
            cout<<endl;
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
