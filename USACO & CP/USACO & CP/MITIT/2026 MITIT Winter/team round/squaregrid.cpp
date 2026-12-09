#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

bool is_perfect(ll n) {
    ll s = sqrt(n);
    return s*s == n; 
}

void solve() {
    int n; cin >> n; 
    vector<int> rows[] = {vector<int>(n), vector<int>(n)};

    for (int& i : rows[0]) cin >> i; 

    for (int i = 1; i < n; i++) {
        if (!is_perfect(rows[0][i] + rows[0][i-1])) {
            cout << "-1\n";
            return; 
        }
    }

    rows[1][0] = rows[0][1];
    for (int i = 1; i < n; i++) {
        rows[1][i] = rows[0][i-1];
    }

    for (int i = 0; i < n; i++) {
        for (int j : rows[i & 1]) cout << j << " "; 
        cout << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; cin >> t; 
    while(t--)
        solve();
}