#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

void solve() {
    int n; cin >> n; 
    vector<pair<int, int>> guesses(n);

    map<int, int> num_freq;
    map<pair<int, int>, int> guess_freq; 
    for (auto& [a, b] : guesses) {
        cin >> a >> b;
        if (a > b) swap(a, b);

        num_freq[--a]++;
        num_freq[--b]++; 
        guess_freq[{min(a, b), max(a, b)}]++; 
    }

    vector<pair<int, int>> ans;
    for (auto [guess, freq] : guess_freq) {
        if (freq != 1) continue; 
        
        auto [a, b] = guess; 
        if (num_freq[a] + num_freq[b] == n-1 && 
            guesses[a].first != b && guesses[a].second != b &&
            guesses[b].first != a && guesses[b].second != a
        ) {
            ans.emplace_back(a, b);
        }
    }

    cout << ans.size() << '\n';
    sort(all(ans));
    for (auto [x, y] : ans) {
        cout << x+1 << ' ' << y+1 << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; cin >> t; 
    while(t--)
        solve();
}