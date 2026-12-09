#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

void solve() {
    int n; cin >> n;
    vector<ll> h(n);

    for (ll& i : h) cin >> i; 


    ll ans = 0; 

    for (int k = 0; k < n; k++) {
        ll prev = h[k]; 
        h[k] = 1e18; 
        ll pairs = 0; 
        for (int a = 0; a < n-1; a++) {
            for (int b = a+1; b < n; b++) {
                pairs++; 
                for (int c = a+1; c < b; c++) {
                    __int128_t l = (__int128_t) (h[c] - h[a]) * (b - a); 
                    __int128_t r = (__int128_t) (h[b] - h[a]) * (c - a); 

                    if (l >= r) {
                        pairs--;
                        break; 
                    } 
                }
            }
        }
        h[k] = prev; 
        ans = max(ans, pairs);
    }

    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; cin >> t; 
    while(t--)
        solve();
}