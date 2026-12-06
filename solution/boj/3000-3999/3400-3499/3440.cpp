// BOJ 3440 - Gates of Logic
// 난이도: Diamond IV
// 푼 날짜: 2023-12-26
// https://www.acmicpc.net/problem/3440

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;

enum Kind {
    Input, Port, Gate, Negation, Output
};

class Node {
public:
    int v;
    Kind kind;
    char ex_kind;
    int value;
    
    Node() {}
    Node(int v1, Kind k, char exk, int val): v(v1), kind(k), ex_kind(exk), value(val) {}
};

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

void bfs(vector<string> &logic, vector<vector<int>> &visited, vector<vector<int>> &group, 
    vector<pair<int, int>> &edges, vector<pair<int, int>> &starts, vector<Node> &nodes, int &vnum, int n, int m) {
    
    queue<pair<int, int>> q;
        
    for (int i = 0; i < starts.size(); i++) {
        auto p = starts[i];
        visited[p.first][p.second] = 3;
        group[p.first][p.second] = i;
        q.push(p);
    }
    
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        
        char cur = logic[x][y];

        // i = 0, 1: vertical, 2, 3: horizontal
        // Dash(-), Port(=), Hash(#) accept only horizontals.
        // Pipe(|) accepts only verticals.
        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            
            if ((cur == '-' || cur == '=' || cur == '#') && i < 2) continue;
            if ((cur == '0' || cur == '1') && i != 3) continue;
            if (cur == '|' && i >= 2) continue;
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            
            char next = logic[nx][ny];
            
            if (next == ' ') continue;
            if (i < 2 && next == '-') continue;
            if (i >= 2 && next == '|') continue;
            
            // If it is crossing.. check visited in two way by using bits 0 and 1
            // If bit 0 is on, then it is visited vertically.
            // If bit 1 is on, then it is visited horizontally.
            // What about group..?
            if (next == 'x') {
                if (i < 2) {
                    if (visited[nx][ny] & 1) continue;
                    
                    int kx = nx;
                    while (logic[kx][ny] == 'x') {
                        visited[kx][ny] |= 1;
                        kx += dx[i];
                    }
                    
                    visited[kx][ny] = 3;
                    group[kx][ny] = group[x][y];
                    q.push({kx, ny});
                }
                else {
                    if (visited[nx][ny] & 2) continue;
                    
                    int ky = ny;
                    while (logic[nx][ky] == 'x') {
                        visited[nx][ky] |= 2;
                        ky += dy[i];
                    }
                    
                    visited[nx][ky] = 3;
                    q.push({nx, ky});
                    
                    if (logic[nx][ky] == '=') {
                        group[nx][ky] = vnum;
                        edges.push_back({group[x][y], vnum});
                        nodes.push_back(Node(vnum++, Port, 0, 0));
                    }
                    else group[nx][ky] = group[x][y];
                }
                
                continue;
            }
            
            if (next == '#') {
                // Accept only left-to-right direction
                if (i == 2) continue;
                
                if (visited[nx][ny]) {
                    edges.push_back({group[x][y], group[nx][ny]});
                    continue;
                }
                
                int kx = nx;
                int ky = ny;
                
                while (kx >= 0 && logic[kx][ky] == '#') kx--;
                kx++;
                
                while (ky < m && logic[kx][ky] == '#') ky++;
                
                char gate_kind = '?';
                
                int gn = vnum;
                int len = 0;
                for (int d = kx; d < n && logic[d][ny] == '#'; d++) {
                    for (int e = ny; e < ky; e++) {
                        visited[d][e] = 3;
                        group[d][e] = gn;
                        
                        if (logic[d][e] != '#' && logic[d][e] != ' ') {
                            gate_kind = logic[d][e];
                        }
                    }
                    
                    len++;
                }
                
                edges.push_back({group[x][y], gn});
                nodes.push_back(Node(vnum++, Gate, gate_kind, 0));
                
                for (int d = kx; d < kx + len; d++) {
                    if (logic[d][ky] == 'o') {
                        edges.push_back({gn, vnum});
                        group[d][ky] = vnum;
                        nodes.push_back(Node(vnum++, Negation, 0, 0));
                        visited[d][ky] = 3;
                        q.push({d, ky});
                    }
                    else if (logic[d][ky] == '=') {
                        edges.push_back({gn, vnum});
                        group[d][ky] = vnum;
                        visited[d][ky] = 3;
                        nodes.push_back(Node(vnum++, Port, 0, 0));
                        q.push({d, ky});
                    }
                }
                
                continue;
            }
            
            if (visited[nx][ny]) continue;
            
            visited[nx][ny] = 3;
            
            if (next == '=') {
                group[nx][ny] = vnum;
                edges.push_back({group[x][y], vnum});
                nodes.push_back(Node(vnum++, Port, 0, 0));
            }
            else if (next >= 'A' && next <= 'Z') {
                group[nx][ny] = vnum;
                edges.push_back({group[x][y], vnum});
                nodes.push_back(Node(vnum++, Output, next, 0));
            }
            else {
                group[nx][ny] = group[x][y];
            }
            q.push({nx, ny});
        }
    }
}

int main() {
    fastio;
    
    while (1) {
        int vnum = 0;
        vector<string> logic;
        vector<Node> nodes;
        vector<pair<int, int>> starts;
        
        int m = 0;
        int n = 0;
        while (1) {
            string s;
            getline(cin, s);
            
            if (s[0] == '*') break;
            logic.push_back(s);
            m = max(m, (int) s.size());
            
            for (int j = 0; j < s.size(); j++) {
                if (s[j] == '0') {
                    nodes.push_back(Node(vnum++, Input, 0, 0));
                    starts.push_back({n, j});
                }
                else if (s[j] == '1' && s[j + 1] == '=') {
                    nodes.push_back(Node(vnum++, Input, 0, 1));
                    starts.push_back({n, j});
                }
            }
            n++;
        }
        
        if (n == 0) break;
        
        for (int i = 0; i < n; i++) {
            logic[i] += string(m - logic[i].size(), ' ');
        }
        
        vector<vector<int>> visited(n, vector<int>(m));
        vector<vector<int>> group(n, vector<int>(m, -1));
        vector<pair<int, int>> edges;
        
        // Search bfs.
        bfs(logic, visited, group, edges, starts, nodes, vnum, n, m);
        
        // After bfs, find remaining gate nodes
        vector<pair<int, int>> rem_starts;
        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (logic[i][j] == '#' && visited[i][j] == 0) {
                    int x = i;
                    int y = j;
                    
                    int val = 0;
                    while (x < n && logic[x][j] == '#') x++;
                    while (y < m && logic[i][y] == '#') y++;
                    
                    for (int a = i; a < x; a++) {
                        for (int b = j; b < y; b++) {
                            visited[a][b] = 3;
                            
                            if (logic[a][b] == '&') val = 1;
                        }
                    }
                    
                    int gn = vnum;
                    nodes.push_back(Node(vnum++, Port, 0, val));
                    
                    for (int a = i; a < x; a++) {
                        if (logic[a][y] == 'o') {
                            visited[a][y] = 3;
                            group[a][y] = vnum;
                            
                            edges.push_back({gn, vnum});
                            nodes.push_back(Node(vnum++, Negation, 0, 0));
                            rem_starts.push_back({a, y});
                        }
                        else if (logic[a][y] == '=') {
                            visited[a][y] = 3;
                            group[a][y] = vnum;
                            
                            edges.push_back({gn, vnum});
                            nodes.push_back(Node(vnum++, Port, 0, 0));
                            rem_starts.push_back({a, y});
                        }
                    }
                }
            }
        }
        
        bfs(logic, visited, group, edges, rem_starts, nodes, vnum, n, m);
        
        int ns = nodes.size();
        vector<vector<int>> graph_edges(ns);
        vector<int> indeg(ns);
        
        for (auto p: edges) {
            graph_edges[p.first].push_back(p.second);
            indeg[p.second]++;
        }
        
        vector<int> mem_indeg(indeg);
        
        queue<int> tq;
        for (int i = 0; i < ns; i++) {
            if (indeg[i] == 0) tq.push(i);
        }
        
        vector<int> value(26, -1);
        while (!tq.empty()) {
            int v = tq.front();
            tq.pop();
            
            int node_val = nodes[v].value;
            if (nodes[v].kind == Gate) {
                char exk = nodes[v].ex_kind;
                
                if (exk == '&') {
                    node_val = (node_val == mem_indeg[v]) ? 1 : 0;
                }
                else if (exk == '1') {
                    node_val = (node_val > 0) ? 1 : 0;
                }
                else {
                    node_val = node_val % 2;
                }
            }
            else if (nodes[v].kind == Output) {
                value[nodes[v].ex_kind - 'A'] = node_val;
            }
            else if (nodes[v].kind == Negation) {
                node_val = 1 - node_val;
            }
            
            for (int c: graph_edges[v]) {
                nodes[c].value += node_val;
                
                if (--indeg[c] == 0) {
                    tq.push(c);
                }
            }
        }
        
        for (int i = 0; i < 26; i++) {
            if (value[i] >= 0) {
                cout << (char) (i + 'A') << "=" << value[i] << "\n";
            }
        }
        
        cout << "\n";
    }
}
