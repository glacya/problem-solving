// BOJ 8944 - 이진 검색 트리 2
// 난이도: Platinum V
// 푼 날짜: 2023-07-08
// https://www.acmicpc.net/problem/8944

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;
constexpr ll mod = 9999991;

vector<vector<ll>> c(21, vector<ll>(21));

ll comb(ll n, ll r) {
    ll rm = min(n - r, r);
    
    if (rm == 0) {
        c[n][rm] = 1;
        return 1;
    }
    
    if (c[n][rm] > 0) return c[n][rm];
    
    c[n][rm] = (comb(n - 1, rm - 1) + comb(n - 1, rm)) % mod;
    return c[n][rm];
}

class Node {
public:
    Node *left = NULL;
    Node *right = NULL;
    int key;
    ll size = 1;
    ll value = 1;
    
    Node() {}
    Node(int k) {
        this->key = k;
    }
    
    void insert(int k) {
        this->size++;
        if (k < this->key) {
            if (this->left == NULL) {
                // cout << "Inserted " << k << "\n";
                this->left = new Node(k);
            }
            else {
                this->left->insert(k);
            }
        }
        else {
            if (this->right == NULL) {
                // cout << "Inserted " << k << "\n";
                this->right = new Node(k);
            }
            else {
                this->right->insert(k);
            }
        }
    }
    
    void dealloc() {
        if (this->left) {
            this->left->dealloc();
        }
        
        if (this->right) {
            this->right->dealloc();
        }
        // cout << "Deallocated " << this->key << "\n";
        delete this;
    }
    
    ll calculate() {
        ll cases = 1;
        ll n = 0;
        ll r = 0;
        
        if (this->left) {
            cases *= this->left->calculate();
            cases %= mod;
            n += this->left->size;
            r = max(this->left->size, r);
        }
        
        if (this->right) {
            cases *= this->right->calculate();
            cases %= mod;
            n += this->right->size;
            r = max(this->right->size, r);
        }
        
        cases *= comb(n, r);
        cases %= mod;
        return cases;
    }
};

class Tree {
public:
    Node *root = NULL;
    
    Tree() {}
    
    void insert(int key) {
        if (this->root == NULL) {
            // cout << "Inserted " << key << "\n";
            this->root = new Node(key);
        }
        else {
            this->root->insert(key);
        }
    }
    
    void dealloc() {
        if (this->root == NULL) return;
        
        this->root->dealloc();
    }
    
    ll calculate() {
        if (this->root == NULL) return 0;
        
        return this->root->calculate();
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int t;
    cin >> t;
    
    for (int z = 0; z < t; z++) {
        int N;
        cin >> N;
        
        Tree *tree = new Tree();
        
        for (int i = 0; i < N; i++) {
            int x;
            cin >> x;
            
            tree->insert(x);
        }
        
        cout << tree->calculate() << "\n";
        
        tree->dealloc();
        
        delete tree;
    }
    return 0;
}
