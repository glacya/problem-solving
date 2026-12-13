// BOJ 14426 - 접두사 찾기
// 난이도: Silver I
// 푼 날짜: 2023-12-04
// https://www.acmicpc.net/problem/14426

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

class Node {
public:
    map<char, Node *> next;
    bool has_entry;
    
    Node() {
        this->has_entry = false;
    }
    
    void insert(string &s, int index) {
        if (index == s.size()) {
            this->has_entry = true;
            return;
        }
        
        if (this->next.find(s[index]) == this->next.end()) {
            this->next[s[index]] = new Node;
        }
        
        this->next[s[index]]->insert(s, index + 1);
    }
    
    bool query(string &s, int index) {
        if (index == s.size()) {
            return this->has_entry || !this->next.empty();
        }
        
        if (this->next.find(s[index]) == this->next.end()) {
            return false;
        }
        
        return this->next[s[index]]->query(s, index + 1);
    }
    
    void dealloc() {
        for (auto p: this->next) {
            if (p.second) p.second->dealloc();
        }
        
        delete this;
    }
};

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    Node *trie = new Node;
    
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        
        trie->insert(s, 0);
    }
    
    int cnt = 0;
    for (int i = 0; i < m; i++) {
        string s;
        cin >> s;
        
        if (trie->query(s, 0)) cnt++;
    }
    
    cout << cnt;
}
