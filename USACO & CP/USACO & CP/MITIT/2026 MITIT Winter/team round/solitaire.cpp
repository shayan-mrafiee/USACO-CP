#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

void solve() {
    int n; cin >> n; 
    vector<int> a(n);

    for (int& i : a) cin >> i; 

    int ans = 1; 
    set<pair<int, int>> slots; 
    int r = n-1;
    for (int l = n-1; l >= 0; l--) {
        if (l == 0) {
            slots.insert({a[l], a[r]});
            ans = max(ans, (int) slots.size());
        }
        else if (a[l-1] + 1 != a[l]) {
            auto it = slots.upper_bound({a[l]-1, a[l]-1}); 
            pair<int, int> p = {a[l], a[r]};
            if (!slots.empty()) it--;
            if (!slots.empty() && it->second == a[l]-1) {
                p.first = it->first; 
                slots.erase(it); 
                slots.insert(p);
                ans = max(ans, (int) slots.size());
            }
            else {
                slots.insert({a[l], a[r]});
                ans = max(ans, (int) slots.size()); 
            }

            it = slots.lower_bound({a[r]+1, 0});
            if (it != slots.end() && it->first == p.second+1) {
                slots.erase(p);
                slots.insert({p.first, it->second});
                slots.erase(it);
            }
            r = l-1; 
        }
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