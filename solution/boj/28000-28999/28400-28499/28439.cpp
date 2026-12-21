// BOJ 28439 - 행렬 연산 (연산 찾기)
// 난이도: Platinum V
// 푼 날짜: 2023-08-07
// https://www.acmicpc.net/problem/28439

#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9 + 7;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> matrix(n, vector<int>(m));
    unordered_map<int, int> row_freq;
    unordered_map<int, int> col_freq;

    bool imp = false;
    
    for (int i = 0; i < n; i++) {
        bool begin = false;
        int diff = 0;
        for (int j = 0; j < m; j++) {
            cin >> matrix[i][j];
            
            if (i > 0) {
                if (!begin) {
                    diff = matrix[i][j] - matrix[i - 1][j];
                    begin = true;
                }
                if (matrix[i][j] - matrix[i - 1][j] != diff) {
                    imp = true;
                    break;
                }
            }
        }
        
        if (imp) {
            cout << -1;
            return 0;
        }
    }
    
    if (imp) {
        cout << -1;
        return 0;
    }
    
    unordered_map<int, int> freq;
    int max_value = -1;
    int max_freq = 0;
      
	for (int i = 0; i < m; i++) {
		 if (freq.find(matrix[0][i]) == freq.end()) {
		 	freq[matrix[0][i]] = 0;
		 }
		 
		 freq[matrix[0][i]]++;
		 
		 if (freq[matrix[0][i]] > max_freq) {
		 	max_freq = freq[matrix[0][i]];
		 	max_value = matrix[0][i];
		 }
	}
	
	for (int i = 0; i < n; i++) {
		int value = matrix[0][0] - matrix[i][0];
		if (freq.find(value) == freq.end()) {
			freq[value] = 0;
		}
		
		freq[value]++;
		
		if (freq[value] > max_freq) {
			max_freq = freq[value];
			max_value = value;
		}
	}
	
	cout << n + m - max_freq << "\n";
	
	for (int i = 0; i < n; i++) {
	 	if (max_value - (matrix[0][0] - matrix[i][0])) {
	 		cout << "1 " << (i + 1) << " " << (max_value - (matrix[0][0] - matrix[i][0])) << "\n";	
	 	}  
	}
	
	for (int i = 0; i < m; i++) {
	 	if (max_value - matrix[0][i]) {
	 		cout << "2 " << (i + 1) << " " << (matrix[0][i] - max_value) << "\n";	
	 	}  
	}
    
    return 0;
}
