#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

void solve() {
    int n; cin >> n; 
    string s; cin >> s; 

    int ans = 0; 
    int red = 0; 
    for (char c : s) {
        if (c == 'B') {
            ans += red/2 + 1; 
            red = 0; 
        }
        else 
            red++; 
    }
    ans += red/2;

    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; cin >> t; 
    while(t--)
        solve();
}