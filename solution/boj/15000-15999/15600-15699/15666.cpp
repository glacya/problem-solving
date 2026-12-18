// BOJ 15666 - N과 M (12)
// 난이도: Silver II
// 푼 날짜: 2023-02-27
// https://www.acmicpc.net/problem/15666

#include <vector>
#include <iostream>
#include <algorithm>
#include <unordered_set>
#include <string>

using namespace std;

void list_formats(vector<int> mid_list, int N, int M, unordered_set<string> &records, vector<int> &num_list) {
    if (mid_list.size() == M) {
        string output = "";
        for (int i = 0; i < M; i++) {
            output += to_string(mid_list[i]) + " ";
        }
        output += "\n";
        
        if (records.find(output) == records.end()) {
            cout << output;
            records.insert(output);
        }
        return;
    }
    
    for (int i = 0; i < N; i++) {
        if (mid_list.empty() || num_list[i] >= mid_list.back())  {
            vector<int> next_list = mid_list;
            next_list.push_back(num_list[i]);
            list_formats(next_list, N, M, records, num_list);
        }
    }
}

int main(void) {
    int N, M;
    cin >> N >> M;
    
    vector<int> num_list(N);
    
    for (int i = 0; i < N; i++) {
        cin >> num_list[i];
    }
    
    sort(num_list.begin(), num_list.end());
    
    vector<int> empty_list;
    unordered_set<string> records;
    list_formats(empty_list, N, M, records, num_list);
    
    return 0;
}
