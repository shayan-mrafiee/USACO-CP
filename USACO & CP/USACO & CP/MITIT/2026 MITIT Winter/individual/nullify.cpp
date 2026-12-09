#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

void solve() {
    int n, m, k; cin >> n >> m >> k; 

    vector<vector<int>> c(n, vector<int>(k));

    for (vector<int>& v : c) {
        for (int& i : v) cin >> i; 
        sort(all(v));
        v.erase(unique(all(v)), v.end());
    }

    map<int, int> ocr;
    for (vector<int>& v: c) {
        vector<int> best; 
        int cnt = 1; 

        int l = 0; 
        vector<int> run; 
        for (int r = 0; r < v.size(); r++) {
            if (v[r] - v[l] == r - l) {
                run.push_back(v[r]);
            }
            else {
                if (run.size() > best.size()) {
                    best = run; 
                    cnt = 1; 
                }
                else if (run.size() == best.size()) {
                    cnt++; 
                }

                run = {v[r]};
                l = r; 
            }
        }

        if (run.size() > best.size()) {
            best = run; 
            cnt = 1; 
        }
        else if (run.size() == best.size()) {
            cnt++; 
        }

        if (cnt == 1) {
            for (int i : best) {
                ocr[i]++;
            }
        }
    }

    int ans = 0; 
    for (auto [a, b] : ocr) {
        ans = max(ans, b);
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