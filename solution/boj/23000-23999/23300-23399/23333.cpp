// BOJ 23333 - Digion
// 난이도: Platinum V
// 푼 날짜: 2023-10-16
// https://www.acmicpc.net/problem/23333

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

bool perfect(string &s) {
    return s.substr(0, s.size() / 2) == string(s.size() / 2, '(');
}

string increment(string digion) {
    // cout << "inc: " << digion << "\n";
    
    if (perfect(digion)) {
        // cout << "..digion is perfect\n";
        string output = "";
        for (int i = 0; i <= digion.size() / 2; i++) {
            output += "()";
        }
        return output;
    }
    
    int weight = digion.size() / 2;
    int depth = 0;
    int index = 0;
    do {
        if (digion[index] == '(') depth++;
        else depth--;
        
        index++;
    } while (depth > 0);
    
    string inner = digion.substr(1, index - 2);
    string outer = digion.substr(index);
    
    if (perfect(outer)) {
        string new_inner = "(" + increment(inner) + ")";
        int inner_size = new_inner.size();
        for (int i = 0; i < ((int) digion.size() - inner_size) / 2; i++) {
            new_inner += "()";
        }
        
        return new_inner;
    }
    else {
        // cout << "..incrementing outer string..\n";
        string new_outer = "(" + inner + ")" + increment(outer);
        return new_outer;
    }
}

int main() {
    fastio;
    
    string digion;
    cin >> digion;
    
    digion = digion.substr(0, digion.size() - 1);
    
    // string digion = "";
    
    // for (int i = 0; i < 10000; i++) {
    //     digion = increment(digion);
    //     cout << digion << "\n";
    // }
    cout << increment(digion);
}
