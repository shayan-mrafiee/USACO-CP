#include <bits/stdc++.h>

using namespace std; 
using ll = long long; 
using pii = pair<int, int>; 

/**
 * Can't scroll up with folders 
 * if can't do anything with current view, scroll down folders IF there's a later one that would go into a folder 
 * scrol down in folders as a last resort 
 */

void solve() {
    int M, N, K; cin >> M >> N >> K; 
    vector<int> f(N);

    for (int& i : f) cin >> i; 

    vector<int> suffix_min(N); suffix_min.back() = f.back();
    for (int i = N-2; i >= 0; i--) {
        suffix_min[i] = min(suffix_min[i+1], f[i]);
    }

    vector<bool> in_stack(N), filed(N);
    int sz = 0; 
    queue<pii> q; // (f[i], i)
    priority_queue<pii, vector<pii>, greater<pii>> pq; // (f[i], i)
    vector<int> st; 
    int folder_upper_bound;

    for (int i = 0; i < N; i++) {
        folder_upper_bound = min(M, suffix_min[i] + K - 1);

        while (!pq.empty() && pq.top().first <= folder_upper_bound) {
            auto [_, i] = pq.top(); pq.pop(); 
            sz -= !in_stack[i];
            filed[i] = !in_stack[i];
        }

        if (sz == K) {
            while (filed[q.front().second]) q.pop(); 
            in_stack[q.front().second] = true; 
            st.push_back(q.front().first);
            q.pop();
            sz--; 
        }

        if (f[i] > folder_upper_bound) {
            q.push({f[i], i});
            pq.push({f[i], i});
            sz++; 
        }
    }

    while (!q.empty()) {
        if (!filed[q.front().second]) st.push_back(q.front().first);
        if (!pq.empty()) pq.pop();
        q.pop(); 
    }
    while (!pq.empty()) pq.pop(); 

    if (st.empty()) {
        cout << "YES\n";
        return; 
    }

    int folder_lower_bound = folder_upper_bound - K + 1; 
    vector<int> prefix_min(st.size()); prefix_min[0] = st[0];
    for (int i = 1; i < prefix_min.size(); i++) {
        prefix_min[i] = min(prefix_min[i-1], st[i]);
    }

    for (int i = st.size()-1; i >= 0; i--) {
        if (st[i] < folder_lower_bound) {
            cout << "NO\n"; return; 
        }
        if (pq.size() > K) {
            cout << "NO\n"; return; 
        }
        folder_upper_bound = max(min(M, prefix_min[i] + K - 1), folder_upper_bound); 

        while (!pq.empty() && pq.top().first <= folder_upper_bound) {
            pq.pop(); 
        }

        if (st[i] > folder_upper_bound) pq.push({st[i], 0});
    }

    if (!pq.empty()) cout << "NO\n"; 
    else cout << "YES\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T; 
    while (T--)
        solve(); 
}