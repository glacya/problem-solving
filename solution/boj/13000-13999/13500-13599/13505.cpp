// BOJ 13505 - 두 수 XOR
// 난이도: Platinum III
// 푼 날짜: 2023-12-02
// https://www.acmicpc.net/problem/13505

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Node {
public:
    Node *next[2];
    int ending = 0;
    bool expired = false;
    
    Node() {
        this->next[0] = NULL;
        this->next[1] = NULL;
    }
    
    void insert(int x, int index) {
        if (index < 0) {
            this->ending++;
            return;
        }
        
        int b = (x >> index) & 1;
        
        if (this->next[b] == NULL) {
            this->next[b] = new Node;
        }
        
        this->next[b]->insert(x, index - 1);
    }
    
    int query(int x, int index) {
        if (index < 0) return 0;
        
        int b = 1 - ((x >> index) & 1);
        
        if (this->next[b] == NULL) b = 1 - b;
        
        return (b << index) + this->next[b]->query(x, index - 1);
    }
    
    void dealloc() {
        if (this->next[0]) this->next[0]->dealloc();
        if (this->next[1]) this->next[1]->dealloc();
        
        delete this;
    }
};

int main() {
    fastio;
    
    int depth = 30;
    Node *trie = new Node;
    
    int n;
    cin >> n;
    
    int mv = 0;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        
        if (i == 0) trie->insert(x, depth);
        else {
            int v = trie->query(x, depth);
            mv = max(v ^ x, mv);
            trie->insert(x, depth);
        }
    }
    
    cout << mv;
    
    trie->dealloc();
}
