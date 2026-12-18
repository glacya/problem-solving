// BOJ 15655 - N과 M (6)
// 난이도: Silver III
// 푼 날짜: 2023-07-15
// https://www.acmicpc.net/problem/15655

#include <iostream>
#include <vector>
#include <algorithm>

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
    
    int start = 0;
    if (!current.empty()) {
        start = current.back() + 1;
    }
    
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
    
    vector<int> numbers(N);
    
    for (int i = 0; i < N; i++) {
        cin >> numbers[i];
    }
    sort(numbers.begin(), numbers.end());
    
    vector<int> empty;
    make_seq(numbers, empty, M);

    return 0;
}
