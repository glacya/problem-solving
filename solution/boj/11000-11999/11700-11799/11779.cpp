// BOJ 11779 - 최소비용 구하기 2
// 난이도: Gold III
// 푼 날짜: 2021-06-29
// https://www.acmicpc.net/problem/11779

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <queue>
#include <stack>

#pragma warning(disable : 4996)
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

struct comp {
	bool operator()(tuple<int, int, int> p1, tuple<int, int, int> p2) {
		int s1, s2;
		tie(ignore, s1, ignore) = p1;
		tie(ignore, s2, ignore) = p2;
		return s1 > s2;
	}
};

void dijkstra(vector<pair<int, int>>& dist, vector<vector<int>> &edge, int vertex) {
	priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, comp> pq;
	pq.push(make_tuple(vertex, 0, -1));
	int lv = vertex;
	dist[vertex] = make_pair(0, -1);

	for (int q = 0; q < (int)dist.size() - 1; q++) {
		auto &tp = pq.top();
		int t;
		tie(t, ignore, ignore) = tp;
		pq.pop();

		for (int i = 1; i < (int)edge.size(); i++) {
			if ((edge[t][i] != 0x7fffffff) && (dist[i].first > dist[t].first + edge[t][i])) {
				dist[i] = make_pair(dist[t].first + edge[t][i], t);
				pq.push(make_tuple(i, dist[i].first, t));
			}
		}
	}

}

void trace(vector<pair<int, int>>& dist, int vertex, int count) {
	if (vertex < 0) {
		cout << count << "\n";
	}
	else {
		trace(dist, dist[vertex].second, count + 1);
		cout << vertex << " ";
	}
}

int main(void) {
	//ios::sync_with_stdio(false);
	//cin.tie(NULL);
	//cout.tie(NULL);

	int V, E;
	cin >> V >> E;
	vector<vector<int>> edge(V + 1, vector<int>(V + 1, 0x7fffffff));
	vector<pair<int, int>> dist(V + 1, make_pair(0x7fffffff, 0));

	for (int i = 0; i < E; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		if (edge[u][v] > w) edge[u][v] = w;
	}

	int v1, v2;
	cin >> v1 >> v2;

	dijkstra(dist, edge, v1);
	cout << dist[v2].first << "\n";

	trace(dist, v2, 0);

	return 0;
}
