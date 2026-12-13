// BOJ 13549 - 숨바꼭질 3
// 난이도: Gold V
// 푼 날짜: 2023-02-27
// https://www.acmicpc.net/problem/13549

#include <vector>
#include <iostream>
#include <algorithm>
#include <string>

using namespace std;

class Next {
public:
    int pos;
    int time;
    
    Next(int pos, int time) {
        this->pos = pos;
        this->time = time;
    }
};

int main(void) {
    int N, K;
    
    cin >> N >> K;
    
    if (N >= K) {
        cout << N - K;
        return 0;
    }
    
    const int max_index = 100001;
    
    vector<int> search_time(max_index, 0x7fffffff);
    
    vector<Next> node_to_visit;
    node_to_visit.push_back(Next(N, 0));
    
    bool searching = true;
    int time_limit = 100000;
    
    while (true) {
        vector<Next> next_to_visit;
        if (node_to_visit.empty()) break;
        
        for (Next node: node_to_visit) {
            if (node.pos == K) {
                time_limit = node.time;
            }
            
            if (node.time <= time_limit) {
                if (search_time[node.pos] > node.time) {
                    search_time[node.pos] = node.time;
                    if (node.pos > 0) {
                        next_to_visit.push_back(Next(node.pos - 1, node.time + 1));
                    }
                    if (node.pos + 1 < max_index) {
                        next_to_visit.push_back(Next(node.pos + 1, node.time + 1));
                    }
                    if (node.pos * 2 < max_index) {
                        next_to_visit.push_back(Next(node.pos * 2, node.time));
                    }
                }
            }
        }
        node_to_visit = next_to_visit;
    }
    
    cout << search_time[K];
    
    return 0;
}
