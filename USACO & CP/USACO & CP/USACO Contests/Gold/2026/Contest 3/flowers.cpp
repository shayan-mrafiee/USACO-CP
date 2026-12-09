#include <bits/stdc++.h>
using namespace std;
using ll = long long; 
using pii = pair<int, int>; 
using ti = tuple<int, int, int>; 

/**
 * iterate and track which destinations visit all flowers on their path 
 * start from those destinations and go back to 1, marking which farms can get a flower 
 * iterate f over [1, N-1] and if the farm can have a flower -> 1 else 0
 */

const int MAX_N = 2e5;

int N, M, K, L; 
int dist[MAX_N], flowers[MAX_N];
vector<int> adj[MAX_N];
bool has_flower[MAX_N], is_dest[MAX_N], can_flower[MAX_N];
queue<int> bfs_q; 

void bfs() {
    while (!bfs_q.empty()) {
        int u = bfs_q.front(); bfs_q.pop(); 
        if (can_flower[u]) continue;

        can_flower[u] = true; 

        for (int v : adj[u]) {
            if (!can_flower[v] && dist[v] == dist[u] - 1 && flowers[v] >= flowers[u]-1) {
                bfs_q.push(v);
            }
        }
    }
}

void dijkstra() {
    priority_queue<ti> pq; // (-dist, flowers, u)
    dist[0] = 0; 
    pq.push({0, 0, 0});
    vector<bool> visited(N);

    while (!pq.empty()) {
        auto [d, f, u] = pq.top(); pq.pop();
        if (visited[u]) continue; 
        
        visited[u] = true;
        flowers[u] = f;

        if (is_dest[u] && f == K) {
            bfs_q.push(u);
        }

        for (int v : adj[u]) {
            if (!visited[v] && dist[u] + 1 < dist[v] && flowers[u] + has_flower[v] >= flowers[v]) {
                dist[v] = dist[u] + 1; 
                pq.emplace(-dist[v], flowers[u] + has_flower[v], v);
            }
        }
    }
}

void solve() {
    cin >> N >> M >> K >> L;

    for (int i = 0; i < N; i++) {
        dist[i] = 1e9; 
        flowers[i] = 0; 
        has_flower[i] = is_dest[i] = can_flower[i] = false; 
        adj[i].clear(); 
    }
    bfs_q = {}; 

    for (int i = 0; i < K; i++) {
        int s; cin >> s; 
        has_flower[--s] = true; 
    }

    for (int i = 0; i < L; i++) {
        int d; cin >> d; 
        is_dest[--d] = true; 
    }

    while (M--) {
        int u, v; cin >> u >> v; 
        adj[--u].push_back(--v);
        adj[v].push_back(u);
    }

    dijkstra();
    bfs(); 

    for (int f = 1; f < N; f++) {
        cout << can_flower[f];
    }
    cout << "\n";
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0); 

    int T; cin >> T;
    while (T--) {
        solve(); 
    }
}