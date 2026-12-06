// BOJ 5639 - 이진 검색 트리
// 난이도: Gold IV
// 푼 날짜: 2021-06-21
// https://www.acmicpc.net/problem/5639

#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <map>
#include <string>

#pragma warning(disable : 4996)
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

class BST {
	class Node {
	public:
		int key;
		Node* left;
		Node* right;

	public:
		Node() {
			key = -1;
			left = NULL;
			right = NULL;
		}
		Node(int key) {
			this->key = key;
			left = NULL;
			right = NULL;
		}

	};

private:
	Node* root;
	vector<Node*> alloc;

	void add_in(int nkey, Node* node) {
		if (nkey > node->key) {
			if (node->right) add_in(nkey, node->right);
			else {
				Node* x = new Node(nkey);
				node->right = x;
				//cout << "Created new node with key = " << x->key << endl;
				alloc.push_back(x);
			}
		}
		else {
			if (node->left) add_in(nkey, node->left);
			else {
				Node* x = new Node(nkey);
				node->left = x;
				//cout << "Created new node with key = " << x->key << endl;
				alloc.push_back(x);
			}
		}
	}
	void post_in(Node* node) {
		if (!node) return;
		post_in(node->left);
		post_in(node->right);
		cout << node->key << "\n";
		return;
	}


public:
	BST() {
		root = NULL;
	}
	~BST() {
		for (auto x : alloc) {
			delete x;
		}
	}

	void add(int nkey) {
		if (root) add_in(nkey, root);
		else {
			Node* x = new Node(nkey);
			root = x;
			alloc.push_back(x);
			//cout << "Root node with key = " << x->key << endl;
		}
	}
	void postorder(void) {
		if (root) post_in(root);
		else cout << "BST is now empty, nothing to traverse\n";
	}
};

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
	BST bst;

	while (1) {
		string k;
		getline(cin, k);
		if (k.size() == 0) break;
		bst.add(stoi(k));
	}
	bst.postorder();

	return 0;
}
