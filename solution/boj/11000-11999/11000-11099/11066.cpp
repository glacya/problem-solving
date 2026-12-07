// BOJ 11066 - 파일 합치기
// 난이도: Gold III
// 푼 날짜: 2023-05-23
// https://www.acmicpc.net/problem/11066

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;
#define fio ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

class Node {
public:
    ll fsize = 0;
    ll acc = 0;
    
    Node(){}
    Node(ll f, ll a) {
        this->fsize = f;
        this->acc = a;
    }
};

int main()
{
    fio;
    int t;
    cin >> t;
    
    for (int i = 0; i < t; i++) {
        int n;
        cin >> n;
        
        vector<vector<Node>> nums(n, vector<Node>(n));
        for (int j = 0; j < n; j++) {
            ll v;
            cin >> v;
            
            nums[j][j] = Node(v, 0);
        }
        
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < n - i; j++) {
                ll min_acc = 1e16;
                ll fsize_ij = nums[j][j].fsize + nums[j + 1][j + i].fsize;
                for (int k = 0; k < i; k++) {
                    Node &left_node = nums[j][j + k];
                    Node &right_node = nums[j + k + 1][j + i];
                    ll acc_sum = fsize_ij + left_node.acc + right_node.acc;
                    min_acc = min(acc_sum, min_acc);
                }
                nums[j][j + i] = Node(fsize_ij, min_acc);
            }
        }
        
        cout << nums[0][n - 1].acc << "\n";
    }
    
}
