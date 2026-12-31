#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

string solve() {
    ll n, m, l1, r1, l2, r2; 
    cin >> n >> m >> l1 >> r1 >> l2 >> r2; 

    if (n <= l1) 
        return "Cat"; 
    if (m + l1 <= l2)
        return "Fish";

    ll net1 = l2 - l1 - 1, net2 = l1 - l2 - 1; 

    if (net1 >= 0)
        return "Fish";
    if (net2 >= 0)
        return "Cat"; 

    
    return ((n-l1) / abs(net1) <= (m + l1 - l2) / abs(net2)) ? "Cat" : "Fish";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; cin >> t; 
    while(t--)
        cout << solve() << "\n"; 
}