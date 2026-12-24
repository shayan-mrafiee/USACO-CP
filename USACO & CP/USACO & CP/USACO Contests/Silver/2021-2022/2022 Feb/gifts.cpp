#include <bits/stdc++.h>

using namespace std; 
using ll = long long; 

vector<vector<int>> adj; 
bitset<500> visited; 
int target; 
bool ok = false; 

void dfs(int u) {
    if (u == target) {
        ok = true; 
        return;
    }
    visited[u] = true; 

    for (int v : adj[u]) {
        if (ok) return; 
        if (!visited[v]) dfs(v);
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0); 

    int N; cin >> N; 
    adj.resize(N);
    
    for (int i = 0; i < N; i++) {
        vector<int> f(N); 
        for (int& i : f) {
            cin >> i; 
            i--; 
        }

        for (int j : f) {
            if (j == i) break; 
            adj[i].push_back(j);
        }
    }

    for (int i = 0; i < N; i++) {
        ok = false; 
        for (int j : adj[i]) {
            ok = false; 
            visited = 0; 
            target = i; 
            dfs(j); 
            if (ok) {
                cout << j+1 << "\n";
                break; 
            }
        }
        if (!ok) cout << i+1 << "\n"; 
    }
}

