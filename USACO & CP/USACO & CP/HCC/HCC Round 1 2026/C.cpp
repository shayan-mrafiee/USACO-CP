#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

int solve() {
    int n, r, c; cin >> n >> r >> c; 

    pair<int, int> corners[] = {{1, 1}, {1, n}, {n, 1}, {n, n}};
    if (n <= 2) return -1; 
    if (count(corners, corners+4, make_pair(r, c))) {
        return 1;
    }
    if (r == 1 || r == n || c == 1 || c == n) {
        return 2; 
    }
    if (n == 3) {
        return -1; 
    }
    if (n == 4) return 3; 
    return 2; 
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; cin >> t; 
    while(t--)
        cout << solve() << "\n";
}