// BOJ 15686 - 치킨 배달
// 난이도: Gold V
// 푼 날짜: 2023-03-04
// https://www.acmicpc.net/problem/15686

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>

using namespace std;

class Entry {
public:
    int x;
    int y;
    
    Entry(int x, int y) {
        this->x = x;
        this->y = y;
    }
};

int compute_city_distance(vector<int> &list, vector<Entry> &houses, vector<Entry> &stores);
int compute_minimum_distance(vector<int> list, int remove_count, vector<Entry> &houses, vector<Entry> &stores);

int compute_city_distance(vector<int> &list, vector<Entry> &houses, vector<Entry> &stores) {
    int distance_sum = 0;
    for (int i = 0; i < houses.size(); i++) {
        int chicken_distance = 0x7fffffff;
        int index = 0;
        for (int s = 0; s < stores.size(); s++) {
            if (index < list.size() && s == list[index]) {
                index++;
            }
            else {
                int dist = abs(houses[i].x - stores[s].x) + abs(houses[i].y - stores[s].y);
                chicken_distance = min(chicken_distance, dist);
            }
        }
        distance_sum += chicken_distance;
    }
    
    return distance_sum;
}

int compute_minimum_distance(vector<int> list, int remove_count, vector<Entry> &houses, vector<Entry> &stores) {
    
    if (list.size() == remove_count) {
        return compute_city_distance(list, houses, stores);
    }
    
    int limit = stores.size();
    int local_maximum = -1;
    if (!list.empty()) {
        local_maximum = list.back();
    }
    int minimum_distance = 0x7fffffff;
    
    for (int i = local_maximum + 1; i < limit; i++) {
        vector<int> next_list = list;
        next_list.push_back(i);
        minimum_distance = min(compute_minimum_distance(next_list, remove_count, houses, stores), minimum_distance);
    }
    
    return minimum_distance;
}

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<Entry> houses;
    vector<Entry> stores;
    
    int x;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> x;
            if (x == 1) houses.push_back(Entry(i, j));
            if (x == 2) stores.push_back(Entry(i, j));
        }
    }
    
    int remove_count = stores.size() - M;
    
    vector<int> list;
    int result = compute_minimum_distance(list, remove_count, houses, stores);
    cout << result;
    
    return 0;
}
