#include <bits/stdc++.h>
using namespace std; 
using ll = long long;

ll solve(ll a, ll b) {
    if (a == b) return 0; 
    if (a > b) return 1 + (a & 1) + solve((a + 1)/2, b);

    return min(b-a, 1 + (b & 1) + solve(a, b/2));
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N; 
    while (N--) {
        ll a, b; cin >> a >> b; 
        cout << solve(a, b) << "\n"; 
    }
}