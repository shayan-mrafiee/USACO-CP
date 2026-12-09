#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

void solve() {
    int n; cin >> n; 
    vector<int> a(n);

    for (int& i : a) cin >> i; 

    sort(all(a));
    int ans = a[0]; 
    ll subtract = a[0]; 
    for (int i = 1; i < n; i++) {
        if ((a[i] - subtract) % ans == 0) {
            subtract += a[i] - subtract;
            continue; 
        }
        subtract += ((a[i] - subtract - 1) / ans) * ans;
        ans = (a[i] - subtract) % ans; 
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