// BOJ 17822 - 원판 돌리기
// 난이도: Gold II
// 푼 날짜: 2023-02-15
// https://www.acmicpc.net/problem/17822

#include <iostream>
#include <vector>

using namespace std;

int rounding(int value, int maximum) {
    int result = value;
    
    while (result >= maximum) {
        result -= maximum;
    }
    
    while (result < 0) {
        result += maximum;
    }
    
    return result;
}

int dfs_disk(int x, int y, int value, int chain, 
			 vector<vector<int>> &disks, 
			 vector<vector<bool>> &visited,
			 vector<int> &offsets) {
	
	if (visited[x][y]) return 0;
	
	if (!value || value != disks[x][y]) return 0;
	
	visited[x][y] = true;
	
	int N = disks.size();
	int M = disks[0].size();
	int removed_count = 0;
	
	disks[x][y] = 0;
	
	if (x > 0) {
		removed_count += 
			dfs_disk(x - 1, rounding(y + offsets[x] - offsets[x - 1], M), value, 
			    chain + 1, disks, visited, offsets);
	}
	
	if (x < N - 1) {
		removed_count += 
			dfs_disk(x + 1, rounding(y + offsets[x] - offsets[x + 1], M), value, 
			    chain + 1, disks, visited, offsets);
	}
	
	if (y == 0) {
		removed_count += dfs_disk(x, M - 1, value, chain + 1, disks, visited, offsets);
		removed_count += dfs_disk(x, 1, value, chain + 1, disks, visited, offsets);
	}
	else if (y == M - 1) {
		removed_count += dfs_disk(x, M - 2, value, chain + 1, disks, visited, offsets);
		removed_count += dfs_disk(x, 0, value, chain + 1, disks, visited, offsets);
	}
	else {
		removed_count += dfs_disk(x, y - 1, value, chain + 1, disks, visited, offsets);
		removed_count += dfs_disk(x, y + 1, value, chain + 1, disks, visited, offsets);
	}
	
	if (!chain && !removed_count) {
	    disks[x][y] = value;
	    return 0;
	}
	return removed_count + 1;
}

int scan_disk(vector<vector<int>> &disks, vector<vector<bool>> &visited, vector<int> &offsets) {
	int N = disks.size();
	int M = disks[0].size();
	
	int removed_count = 0;
	
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < M; j++) {
			if (disks[i][j] && !visited[i][j]) {
				removed_count += dfs_disk(i, j, disks[i][j], 0, disks, visited, offsets);
			}
		}
	}
	
	return removed_count;
}

void reset_visited(vector<vector<bool>> &visited) {
	for (int i = 0; i < visited.size(); i++) {
		for (int j = 0; j < visited[0].size(); j++) {
			visited[i][j] = false;
		}
	}
}

void adjust_disks(vector<vector<int>> &disks) {
    int N = disks.size();
	int M = disks[0].size();
	
	int total = 0;
	int count = 0;
	
	for (int i = 0; i < N; i++) {
	    for (int j = 0; j < M; j++) {
	        if (disks[i][j]) {
	            total += disks[i][j];
	            count++;
	        }
	    }
	}
	
	for (int i = 0; i < N; i++) {
	    for (int j = 0; j < M; j++) {
	        if (disks[i][j]) {
	            if (disks[i][j] * count > total) {
	                disks[i][j]--;
	            }
	            else if (disks[i][j] * count < total) {
	                disks[i][j]++;
	            }
	        }
	    }
	}
}

int main(int argc, char* argv[]) {
	int N, M, T;
	cin >> N >> M >> T;
	
	vector<vector<int>> disks;
	vector<vector<bool>> visited;
	vector<int> offsets;
	
	for (int i = 0; i < N; i++) {
		vector<int> disk;
		for (int j = 0; j < M; j++) {
			int in;
			cin >> in;
			disk.push_back(in);
		}
		disks.push_back(disk);
		offsets.push_back(0);
		
		vector<bool> visited_row(M, false);
		visited.push_back(visited_row);
	}

	for (int t = 0; t < T; t++) {
		int x, d, k;
		cin >> x >> d >> k;
		
		int current_disk = x;
		
		while (current_disk <= N) {
			int offset;
			if (d) {
				offset = offsets[current_disk - 1] - k;
				if (offset < 0) offset += M;
				
			}
			else {
				offset = offsets[current_disk - 1] + k;
				if (offset >= M) offset -= M;
			}
			offsets[current_disk - 1] = offset;
			
			current_disk += x;
		}
		int removed_count = scan_disk(disks, visited, offsets);
		
		if (!removed_count) {
			adjust_disks(disks);
		}
		
		reset_visited(visited);
	}
	
	int total = 0;
	
	for (int i = 0; i < N; i++) {
	    for (int j = 0; j < M; j++) {
	        if (disks[i][j]) {
	            total += disks[i][j];
	        }
	    }
	}
	
	cout << total;
	
	return 0;
}
