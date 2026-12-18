// BOJ 16903 - 수열과 쿼리 20
// 난이도: Platinum III
// 푼 날짜: 2023-12-02
// https://www.acmicpc.net/problem/16903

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
        // cout << "insert " << x << ", " << index << ": ";
        
        int b = (x >> index) & 1;
        // cout << b << "\n";
        
        if (this->next[b] == NULL) {
            this->next[b] = new Node;
        }
        
        this->next[b]->insert(x, index - 1);
    }
    
    void remove(int x, int index) {
        if (index < 0) {
            if (--this->ending == 0) {
                this->expired = true;
            }
            return;
        }
        
        int b = (x >> index) & 1;
        this->next[b]->remove(x, index - 1);
        
        if (this->next[b]->expired) {
            delete this->next[b];
            this->next[b] = NULL;
        }
        
        if (!this->next[0] && !this->next[1]) {
            this->expired = true;
        }
    }
    
    int query(int x, int index) {
        if (index < 0) return 0;
        
        int b = 1 - ((x >> index) & 1);
        
        if (this->next[b] == NULL) b = 1 - b;
        
        // cout << "query " << x << ", " << index << ": choose " << b << "\n";
        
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
    
    int q;
    cin >> q;
    
    int depth = 30;
    Node *trie = new Node;
    
    trie->insert(0, depth);
    
    while (q--) {
        int t, x;
        cin >> t >> x;
        
        if (t == 1) {
            trie->insert(x, depth);
        }
        else if (t == 2) {
            trie->remove(x, depth);
        }
        else {
            cout << (x ^ trie->query(x, depth)) << "\n";
        }
    }
    
    trie->dealloc();
}
