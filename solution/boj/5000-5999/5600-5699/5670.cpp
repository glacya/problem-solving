// BOJ 5670 - 휴대폰 자판
// 난이도: Platinum IV
// 푼 날짜: 2023-11-25
// https://www.acmicpc.net/problem/5670

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

ll total_keys = 0.0;

class Node {
public:
    vector<Node *> next;
    bool has_value = false;
    int count = 0;
    int sole_next = -1;
    
    Node() {
        this->next = vector<Node *>(26, NULL);
    }
    
    void insert(string &s, int index) {
        if (index == s.size()) {
            this->has_value = true;
            return;
        }
        
        char c = s[index];
        if (this->next[c - 'a'] == NULL) {
            count++;
            this->next[c - 'a'] = new Node;
            
            if (count == 1) {
                sole_next = c - 'a';
            }
        }
        
        this->next[c - 'a']->insert(s, index + 1);
    }
    
    void dealloc() {
        for (int i = 0; i < 26; i++) {
            if (this->next[i]) {
                this->next[i]->dealloc();
            }
        }
        
        delete this;
    }
    
    void print(int depth) {
        if (count == 0) return;
        cout << "At depth " << depth << ": ";
        for (int i = 0; i < 26; i++) {
            if (this->next[i])
            cout << (char) (i + 'a') << " ";
        }
        cout << "\n";
        
        for (int i = 0; i < 26; i++) {
            if (this->next[i]) this->next[i]->print(depth + 1);
        }
    }
    
    void cal(ll x) {
        if (this->has_value) {
            // cout << "Added " << x << "\n";
            total_keys += x;
        }
        
        if (count == 1) {
            this->next[sole_next]->cal(this->has_value ? x + 1 : x);
        }
        else if (count > 1) {
            for (int i = 0; i < 26; i++) {
                if (this->next[i]) {
                    this->next[i]->cal(x + 1);
                }
            }
        }
    }
};

int main() {
    fastio;
    
    cout << fixed;
    cout.precision(2);
    
    while (cin) {
        int n;
        cin >> n;
        
        if (cin.eof()) break;
        
        Node *trie = new Node;
        total_keys = 0;
        
        for (int i = 0; i < n; i++) {
            string s;
            cin >> s;
            
            trie->insert(s, 0);
        }
        
        for (int i = 0; i < 26; i++) {
            if (trie->next[i]) {
                trie->next[i]->cal(1);
            }
        }
        
        // trie->print(1);
        cout << (double) total_keys / (double) n << "\n";
        
        trie->dealloc();
    }
}
