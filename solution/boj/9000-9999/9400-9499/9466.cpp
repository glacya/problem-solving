// BOJ 9466 - 텀 프로젝트
// 난이도: Gold III
// 푼 날짜: 2023-08-08
// https://www.acmicpc.net/problem/9466

#include <iostream>
#include <vector>

using namespace std;

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
	int t;
	cin >> t;
	
	while (t--) {
		int n;
		cin >> n;
		
		vector<bool> visited(n);
		vector<bool> in_team(n);
		vector<bool> teamless(n);
		vector<int> next(n);
		
		for (int i = 0; i < n; i++) {
			cin >> next[i];
			next[i]--;
		}
		
		for (int i = 0; i < n; i++) {
		    if (visited[i]) continue;
		    
		  //  cout << "Finding index " << i + 1 << "\n";
		    
		    int index = i;
		    
		    while (!visited[index]) {
		        visited[index] = true;
		        index = next[index];
		    }
		    
		    if (teamless[index] || in_team[index])  {
		        int curr_index = index;
		        index = i;
		      //  cout << "Met dead end..\n";
		        while (index != curr_index) {
		          //  cout << "Index " << index + 1 << " is teamless\n";
		            teamless[index] = true;
		            index = next[index];
		        }
		        continue;
		    }
		    
		    int cycle_start = index;
		    
		    do {
		      //  cout << "Index " << index + 1 << " is in team\n";
		        in_team[index] = true;
		        index = next[index];
		    } while (index != cycle_start);
		    
		    index = i;
		    while (index != cycle_start) {
		      //  cout << "Index " << index + 1 << " is teamless\n";
		        teamless[index] = true;
		        index = next[index];
		    }
		}
		
		int count = 0;
		for (int i = 0; i < n; i++) {
		    if (teamless[i]) {
		        count++;
		    }
		}
		
		cout << count << "\n";
	}
	
}
