#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'

// Problem Statement
/*
We are given two sets of edges representing two polygonal shapes.
Each edge connects two vertices.
Our goal is to find the minimum number of "cycle rotation" operations
required to transform the first shape into the second.

In each operation:
- You can pick any simple cycle in the current shape,
  rotate its connections cyclically, and get a new shape.
Return the minimum number of operations to reach the target configuration,
or -1 if impossible.
*/

// Small Observations
/*
- Each edge is undirected.
- We can represent the shape as an adjacency map.
- A BFS is used to explore states formed by rotating edges along detected cycles.
- To prevent revisiting the same shape, we use a hash of the edges as a string key.
*/

// Thoughts
/*
1. Normalize all edges (a < b) and sort them.
2. Use BFS to explore from initial to target configuration.
3. For every state, find all simple cycles and rotate edges along them.
4. Keep track of visited configurations via hashing.
*/

vector<pair<int, int>> normalizeEdges(vector<pair<int, int>> edges) {
    for (auto& [u, v] : edges)
        if (u > v) swap(u, v);
    sort(edges.begin(), edges.end());
    return edges;
}

string hashEdges(const vector<pair<int, int>>& edges) {
    string key;
    for (auto [u, v] : edges)
        key += to_string(u) + "-" + to_string(v) + ",";
    return key;
}

void solve() {
    int n;
    cin >> n;

    vector<pair<int, int>> initialEdges(n), targetEdges(n);
    set<int> uniqueNodes;

    for (int i = 0; i < n; i++) {
        cin >> initialEdges[i].first >> initialEdges[i].second;
        uniqueNodes.insert(initialEdges[i].first);
        uniqueNodes.insert(initialEdges[i].second);
    }
    for (int i = 0; i < n; i++)
        cin >> targetEdges[i].first >> targetEdges[i].second;

    vector<int> vertices(uniqueNodes.begin(), uniqueNodes.end());

    vector<pair<int, int>> start = normalizeEdges(initialEdges);
    vector<pair<int, int>> goal = normalizeEdges(targetEdges);

    string startKey = hashEdges(start);
    string goalKey = hashEdges(goal);

    if (startKey == goalKey) {
        cout << 0 << endl;
        return;
    }

    map<string, int> visited;
    queue<pair<vector<pair<int, int>>, int>> q;

    visited[startKey] = 0;
    q.push({start, 0});

    while (!q.empty()) {
        auto [currentEdges, steps] = q.front();
        q.pop();

        map<int, vector<int>> adj;
        for (auto [u, v] : currentEdges) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        set<vector<int>> cycles;
        for (int startNode : vertices) {
            function<void(int, int, vector<int>&, set<int>&)> dfs =
                [&](int node, int parent, vector<int>& path, set<int>& visitedNodes) {
                    path.push_back(node);
                    visitedNodes.insert(node);

                    for (int neighbor : adj[node]) {
                        if (neighbor == parent) continue;

                        if (visitedNodes.count(neighbor)) {
                            auto it = find(path.begin(), path.end(), neighbor);
                            if (it != path.end()) {
                                vector<int> cycle(it, path.end());
                                if (cycle.size() >= 3) {
                                    int minIdx = min_element(cycle.begin(), cycle.end()) - cycle.begin();
                                    rotate(cycle.begin(), cycle.begin() + minIdx, cycle.end());
                                    cycles.insert(cycle);
                                }
                            }
                        } else if (path.size() < vertices.size()) {
                            dfs(neighbor, node, path, visitedNodes);
                        }
                    }

                    path.pop_back();
                    visitedNodes.erase(node);
                };

            vector<int> path;
            set<int> visitedNodes;
            dfs(startNode, -1, path, visitedNodes);
        }

        for (const auto& cycle : cycles) {
            map<int, int> rotation;
            for (int v : vertices)
                rotation[v] = v;

            int sz = (int)cycle.size();
            for (int i = 0; i < sz; i++)
                rotation[cycle[i]] = cycle[(i + 1) % sz];

            vector<pair<int, int>> newEdges;
            for (auto [u, v] : currentEdges)
                newEdges.push_back({rotation[u], rotation[v]});

            newEdges = normalizeEdges(newEdges);
            string newKey = hashEdges(newEdges);

            if (newKey == goalKey) {
                cout << steps + 1 << endl;
                return;
            }

            if (!visited.count(newKey)) {
                visited[newKey] = steps + 1;
                q.push({newEdges, steps + 1});
            }
        }
    }

    cout << -1 << endl;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
