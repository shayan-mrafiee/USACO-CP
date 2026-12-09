#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

void solve() {
    string s; cin >> s; 

    int digit_sum = 0; 
    for (char c : s) {
        digit_sum = (digit_sum + c-'0') % 3; 
    }

    if (digit_sum % 3 == 0 && (s.back() - '0') % 2 == 0) cout << "YES\n";
    else cout << "NO\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; cin >> t; 
    while(t--)
        solve();
}