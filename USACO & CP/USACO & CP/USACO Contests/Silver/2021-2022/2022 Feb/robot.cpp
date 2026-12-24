#include <bits/stdc++.h>

using namespace std; 
using ll = long long; 
using pll = pair<ll, ll>; 

pll operator+(const pll& p1, const pll& p2) {
    return make_pair<ll, ll>(p1.first + p2.first, p1.second + p2.second);
}

pll operator-(const pll& p1, const pll& p2) {
    return make_pair<ll, ll>(p1.first - p2.first, p1.second - p2.second);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N; 
    int n1 = N/2, n2 = N - n1;
    pll target; cin >> target.first >> target.second; 

    vector<pll> half1(n1), half2(n2);

    for (auto& [x, y] : half1) {
        cin >> x >> y; 
    }

    for (auto& [x, y] : half2) {
        cin >> x >> y; 
    }

    map<pll, map<ll, ll>> sizes; // (size, ocr)
    sizes[{0, 0}] = {{0, 1}};
    vector<ll> ans(N);

    for (int k = 1; k < (1 << n1); k++) {
        pll res = {0, 0};
        for (int i = 0; i < n1; i++) {
            if (k & (1 << i)) res = res + half1[i];
        }

        sizes[res][__builtin_popcount(k)]++;

        if (res == target) {
            ans[__builtin_popcount(k)-1]++; 
        }
    }

    for (int k = 1; k < (1 << n2); k++) {
        pll res = {0, 0};
        for (int i = 0; i < n2; i++) {
            if (k & (1 << i)) res = res + half2[i];
        }

        if (!sizes.count(target - res)) continue; 

        for (auto [sz, n] : sizes[target - res]) {
            ans[__builtin_popcount(k) + sz - 1] += n; 
        }
    }

    for (ll i : ans) {
        cout << i << "\n";
    }
}

