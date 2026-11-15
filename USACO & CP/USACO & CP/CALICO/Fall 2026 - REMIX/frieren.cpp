#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

void solve() {
    ll B, L, E; 
    cin >> B >> L >> E; 

    ll M = (E + B) % 50; 
    cout << (L - M >= 0 ? (L - M)/50 + 1 : 0) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; cin >> t; 
    while(t--)
        solve();
}