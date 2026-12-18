// BOJ 15664 - N과 M (10)
// 난이도: Silver II
// 푼 날짜: 2023-07-15
// https://www.acmicpc.net/problem/15664

#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <unordered_set>
#include <string>

using namespace std;
typedef long long ll;
unordered_set<string> records;

void make_seq(vector<int> &numbers, vector<int> &current, int M) {
    if (current.size() == M) {
        string ans;
        for (int x: current) {
            ans += to_string(numbers[x]);
            ans += " ";
        }
        
        if (records.find(ans) == records.end()) {
            records.insert(ans);
            cout << ans << "\n";
        }
        
        return;
    }
    
    int start = 0;
    if (!current.empty()) start = current.back() + 1;
    
    for (int i = start; i < (int) numbers.size(); i++) {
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
    
    // set<int> numbers;
    
    // for (int i = 0; i < N; i++) {
    //     int x;
    //     cin >> x;
        
    //     if (numbers.find(x) == numbers.end()) {
    //         numbers.insert(x);
    //     }
    // }
    
    // vector<int> nv;
    // for (int x: numbers) {
    //     nv.push_back(x);
    // }
    
    vector<int> numbers(N);
    for (int i = 0; i < N; i++) {
        cin >> numbers[i];
    }
    sort(numbers.begin(), numbers.end());
    
    vector<int> empty;
    make_seq(numbers, empty, M);

    return 0;
}
