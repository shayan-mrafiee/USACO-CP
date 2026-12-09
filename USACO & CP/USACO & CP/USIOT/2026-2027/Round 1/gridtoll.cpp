#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
using namespace std;
using ll = long long; 

void solve() {
    ll N, M; cin >> N >> M; 
    ll K; cin >> K; 

    cout << (N * M - 1 == K ? "YES\n" : "NO\n");
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0); 

    int t; cin >> t; 
    while (t--) {
        solve(); 
    }
}