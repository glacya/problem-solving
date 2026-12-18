// BOJ 15665 - N과 M (11)
// 난이도: Silver II
// 푼 날짜: 2023-07-15
// https://www.acmicpc.net/problem/15665

#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;
typedef long long ll;

void make_seq(vector<int> &numbers, vector<int> &current, int M) {
    if (current.size() == M) {
        for (int x: current) {
            cout << numbers[x] << " ";
        }
        cout << "\n";
        
        return;
    }
    
    for (int i = 0; i < (int) numbers.size(); i++) {
        current.push_back(i);
        make_seq(numbers, current, M);
        current.pop_back();
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N, M;
    cin >> N >> M;
    
    set<int> numbers;
    
    for (int i = 0; i < N; i++) {
        int x;
        cin >> x;
        
        if (numbers.find(x) == numbers.end()) {
            numbers.insert(x);
        }
    }
    
    vector<int> nv;
    for (int x: numbers) {
        nv.push_back(x);
    }
    
    vector<int> empty;
    make_seq(nv, empty, M);

    return 0;
}
