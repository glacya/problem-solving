// BOJ 23718 - Silly Substitutions
// 난이도: Platinum IV
// 푼 날짜: 2023-10-26
// https://www.acmicpc.net/problem/23718

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Node {
public:
    Node *left = NULL;
    Node *right = NULL;
    int val;
    
    Node() {}
    Node(int val, Node *left, Node *right) {
        this->val = val;
        this->left = left;
        this->right = right;
    }
};

class LinkedList {
public:
    Node *head = NULL;
    Node *tail = NULL;
    
    LinkedList(){}
};

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    for (int z = 1; z <= t; z++) {
        int n;
        cin >> n;
        
        string str;
        cin >> str;
        
        vector<set<uintptr_t>> entries(10);
        
        LinkedList *slist = new LinkedList;
        
        for (int i = 0; i < n; i++) {
            if (!slist->head) {
                slist->head = new Node((int) (str[i] - '0'), NULL, NULL);
                slist->tail = slist->head;
            }
            else {
                slist->tail->right = new Node((int) (str[i] - '0'), slist->tail, NULL);
                slist->tail = slist->tail->right;
            }
        }
        
        Node *node = slist->head;
        int num_entries = 0;
        while (node) {
            if (node->right && node->right->val == (node->val + 1) % 10) {
                entries[node->val].insert((uintptr_t) node);
                num_entries++;
            }
            node = node->right;
        }
        
        int index = 0;
        while (num_entries > 0) {
            vector<uintptr_t> nullified;
            for (uintptr_t ptrnum: entries[index]) {
                Node *nptr = (Node *) ptrnum;
                if (nptr->right && nptr->right->val == (index + 1) % 10) {
                    Node *right_node = nptr->right;
                    
                    if (nptr->right->right) {
                        nptr->right->right->left = nptr;
                    }
                    else {
                        slist->tail = nptr;
                    }
                    
                    num_entries -= entries[(index + 1) % 10].erase((uintptr_t) right_node);
                    
                    if (nptr->left && (nptr->left->val + 1) % 10 == index) {
                        num_entries -= entries[nptr->left->val].erase((uintptr_t) nptr->left);
                    }
                    
                    nptr->right = nptr->right->right;
                    nptr->val = (index + 2) % 10;
                    delete right_node;
                }
                nullified.push_back(ptrnum);
                num_entries--;
            }
            
            for (uintptr_t ptrnum: entries[index]) {
                Node *nptr = (Node *) ptrnum;
                if (nptr->left && nptr->left->val == (index + 1) % 10) {
                    entries[(index + 1) % 10].insert((uintptr_t) nptr->left);
                    num_entries++;
                }
                    
                if (nptr->right && nptr->right->val == (index + 3) % 10) {
                    entries[(index + 2) % 10].insert(ptrnum);
                    num_entries++;
                }
            }
            
            for (uintptr_t tn: nullified) {
                entries[index].erase(tn);
            }
            
            index = (index + 1) % 10;
        }
        
        node = slist->head;
        cout << "Case #" << z << ": ";
        
        while (node) {
            Node *prev = node;
            cout << node->val;
            node = node->right;
            delete prev;
        }
        delete slist;
        
        cout << "\n";
    }
}
