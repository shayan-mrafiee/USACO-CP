#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

vector<int> comp;
vector<vector<int>> adj; 
int id = 0; 

void dfs(int u) {
    comp[u] = id; 
    for (int v : adj[u]) {
        if (comp[v] == -1) dfs(v);
    }
}

ll get_cost(const vector<int>& comp, int v) {
    auto it = lower_bound(all(comp), v);
    if (it == comp.begin())
        return 1LL * (v - *it) * (v - *it);
    if (it == comp.end()) {
        it--; 
        return 1LL * (v - *it) * (v - *it);
    }

    return min(1LL * (v - *it) * (v - *it), 1LL * (v - *(it-1)) * (v - *(it-1)));
}

void solve() {
    int N, M; cin >> N >> M; 
    adj.assign(N, {});
    comp.assign(N, -1);
    id = 0; 

    while (M--) {
        int a, b; cin >> a >> b; 
        adj[--a].push_back(--b); 
        adj[b].push_back(a);
    }

    for (int u = 0; u < N; u++) {
        if (comp[u] == -1) {
            dfs(u);
            id++;
        }
    }

    if (comp[0] == comp[N-1]) {
        cout << "0\n";
        return; 
    }

    vector<int> comp1, compN; 
    for (int i = 0; i < N; i++) {
        if (comp[i] == 0) comp1.push_back(i);
        else if (comp[i] == comp[N-1]) compN.push_back(i);
    }

    vector<ll> to1(id, LLONG_MAX), toN(id, LLONG_MAX);
    for (int i = 0; i < N; i++) {
        to1[comp[i]] = min(to1[comp[i]], get_cost(comp1, i));
        toN[comp[i]] = min(toN[comp[i]], get_cost(compN, i));
    }

    ll ans = toN[0];
    for (int i = 0; i < N; i++) {
        ans = min(
            ans, 
            to1[comp[i]] + toN[comp[i]]
        );
    }

    cout << ans << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T; 
    while (T--) {
        solve(); 
    }
    
}