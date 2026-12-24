#include <bits/stdc++.h>
using namespace std; 
using ll = long long;
#define all(x) x.begin(), x.end()

vector<vector<pair<int, int>>> adj; 
vector<pair<int, int>> picks; 
vector<int> visited, visited_cycle; 
vector<bool> gets_cereal; 
vector<int> order; 
int start_cereal = -1; 
int ignore_cow = -1;

void find_cycle(int u, int prev = -1) {
    visited_cycle[u] = true; 

    for (auto [v, cow] : adj[u]) {
        if (v == prev) continue; 
        if (visited_cycle[v]) {
            ignore_cow = cow; 
            start_cereal = picks[cow].first;
            return; 
        }
        if (start_cereal != -1) return; 

        find_cycle(v, u);
    }
}

void dfs(int u) {
    visited[u] = true; 

    for (auto [v, cow] : adj[u]) {
        if (visited[v] || cow == ignore_cow) continue; 
        gets_cereal[cow] = visited[v] = true; 
        order.push_back(cow);
        dfs(v);
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N, M; cin >> N >> M;
    adj.resize(M); 
    picks.resize(N);
    visited_cycle.resize(M); 
    visited.resize(M); 
    gets_cereal.resize(N);
    order.reserve(N);

    for (int i = 0; i < N; i++) {
        auto& [f, s] = picks[i];
        cin >> f >> s;
        adj[--f].emplace_back(--s, i); 
        adj[s].emplace_back(f, i);
    }

    for (int i = 0; i < M; i++) {
        start_cereal = ignore_cow = -1; 
        if (visited[i]) continue; 
        find_cycle(i); 
        if (start_cereal == -1) {
            dfs(i); 
        }
        else {
            gets_cereal[ignore_cow] = true; 
            order.push_back(ignore_cow);
            dfs(start_cereal);
        }
    }

    int hungry = 0; 
    for (int i = 0; i < N; i++) {
        if (!gets_cereal[i]) 
            hungry++, order.push_back(i);
    }

    cout << hungry << "\n"; 
    for (int i : order) cout << i+1 << "\n";
}