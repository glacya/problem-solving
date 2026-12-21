// BOJ 17140 - 이차원 배열과 연산
// 난이도: Gold IV
// 푼 날짜: 2023-07-15
// https://www.acmicpc.net/problem/17140

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;
typedef long long ll;

bool comp(pair<int, int> &p1, pair<int, int> &p2) {
    if (p1.second == p2.second) return p1.first < p2.first;
    return p1.second < p2.second;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int r, c, k;
    cin >> r >> c >> k;
    
    r--;
    c--;
    
    vector<vector<int>> A(100, vector<int>(100));
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cin >> A[i][j];
        }
    }
    
    int rows = 3;
    int columns = 3;
    
    for (int t = 0; t <= 100; t++) {
        if (A[r][c] == k) {
            cout << t;
            return 0;
        }
        
        if (rows >= columns) {
            // R operation
            int next_columns = columns;
            for (int i = 0; i < rows; i++) {
                unordered_map<int, int> freq;
                
                for (int j = 0; j < columns; j++) {
                    if (A[i][j] != 0) {
                        if (freq.find(A[i][j]) == freq.end()) {
                            freq[A[i][j]] = 0;
                        }
                        freq[A[i][j]]++;
                    }
                }
                
                vector<pair<int, int>> new_row;
                
                for (auto p: freq) {
                    new_row.push_back(p);
                }
                
                sort(new_row.begin(), new_row.end(), comp);
                
                int array_length = min(50, (int) new_row.size());
                
                for (int j = 0; j < 100; j++) {
                    A[i][j] = 0;
                }
                
                for (int j = 0; j < array_length; j++) {
                    A[i][2 * j] = new_row[j].first;
                    A[i][2 * j + 1] = new_row[j].second;
                }
                
                next_columns = max(next_columns, 2 * array_length);
            }
            columns = next_columns;
        }
        else {
            // C operation
            int next_rows = rows;
            
            for (int i = 0; i < columns; i++) {
                unordered_map<int, int> freq;
                
                for (int j = 0; j < rows; j++) {
                    if (A[j][i] != 0) {
                        if (freq.find(A[j][i]) == freq.end()) {
                            freq[A[j][i]] = 0;
                        }
                        freq[A[j][i]]++;
                    }
                }
                
                vector<pair<int, int>> new_column;
            
                for (auto p: freq) {
                    new_column.push_back(p);
                }
                
                sort(new_column.begin(), new_column.end(), comp);
                
                int array_length = min(50, (int) new_column.size());
                
                for (int j = 0; j < 100; j++) {
                    A[j][i] = 0;
                }
                
                for (int j = 0; j < array_length; j++) {
                    A[2 * j][i] = new_column[j].first;
                    A[2 * j + 1][i] = new_column[j].second;
                }
                
                next_rows = max(next_rows, 2 * array_length);
            }
            rows = next_rows;
        }
        
        // cout << "\nArray at time " << t + 1 << "\n";
        // for (int i = 0; i < rows; i++) {
        //     for (int j = 0; j < columns; j++) {
        //         cout << A[i][j] << " ";
        //     }
        //     cout << "\n";
        // }
    }
    
    cout << -1;

    return 0;
}
