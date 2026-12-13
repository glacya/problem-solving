// BOJ 14502 - 연구소
// 난이도: Gold IV
// 푼 날짜: 2023-03-06
// https://www.acmicpc.net/problem/14502

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

constexpr int SPACE = 0;
constexpr int WALL = 1;
constexpr int VIRUS = 2;

int count_safe_tiles(vector<vector<int>> &lab) {
    int N = lab.size();
    int M = lab[0].size();
    int safe_tiles = 0;
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (lab[i][j] == SPACE) {
                safe_tiles++;
            }
        }
    }
    
    return safe_tiles;
}

void reset_visited(vector<vector<bool>> &visited) {
    for (int i = 0; i < visited.size(); i++) {
        for (int j = 0; j < visited[0].size(); j++) {
            visited[i][j] = false;
        }
    }
}


void dfs(int x, int y, vector<vector<int>> &lab, vector<vector<bool>> &visited) {
    // If tile (x, y) is a WALL, skip.
    if (lab[x][y] == WALL) return;
    
    // If tile (x, y) had already been visited, skip.
    if (visited[x][y]) return;
    
    // Infect the tile!
    lab[x][y] = VIRUS;
    visited[x][y] = true;
    
    int N = visited.size();
    int M = visited[0].size();
    
    if (x > 0) {
        dfs(x - 1, y, lab, visited);
    }
    if (x < N - 1) {
        dfs(x + 1, y, lab, visited);   
    }
    if (y > 0) {
        dfs(x, y - 1, lab, visited);
    }
    if (y < M - 1) {
        dfs(x, y + 1, lab, visited);
    }
}

int compute_maximum_space(vector<vector<int>> &lab, vector<vector<bool>> &visited, vector<int> &viruses, vector<int> walls) {
    int N = lab.size();
    int M = lab[0].size();
    
    if (walls.size() == 3) {
        reset_visited(visited);
        vector<vector<int>> lab_use(lab);
        
        for (int w: walls) {
            int x = w / M;
            int y = w % M;
            lab_use[x][y] = WALL;
        }
        
        for (int virus: viruses) {
            int x = virus / M;
            int y = virus % M;
            
            dfs(x, y, lab_use, visited);
        }
        
        return count_safe_tiles(lab_use);
    }
    
    int start = 0;
    
    if (!walls.empty()) {
        start = walls.back() + 1;
    }
    
    int maximum_space = 0;
    
    for (int i = start; i < N * M; i++) {
        int x = i / M;
        int y = i % M;
        
        if (lab[x][y] == SPACE) {
            vector<int> new_walls = walls;
            new_walls.push_back(i);
            int space = compute_maximum_space(lab, visited, viruses, new_walls);
            maximum_space = max(space, maximum_space);
        }
    }
    
    return maximum_space;
}

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<vector<int>> lab;
    vector<int> viruses;
    vector<vector<bool>> visited;
    
    for (int i = 0; i < N; i++) {
        vector<int> row(M, 0);
        vector<bool> visit(M, false);
        for (int j = 0; j < M; j++) {
            cin >> row[j];
            if (row[j] == VIRUS) {
                viruses.push_back(i * M + j);
            }
        }
        visited.push_back(visit);
        lab.push_back(row);
    }
    
    vector<int> empty_vector;
    int answer = compute_maximum_space(lab, visited, viruses, empty_vector);
    
    cout << answer;

    return 0;
}
