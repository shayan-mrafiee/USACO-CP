#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

const int JUMPS = 1e9; 

void solve() {
    int n; cin >> n;
    vector<int> b(n);
    set<int> not_ones; 

    for (int i = 0; i < n; i++) {
        cin >> b[i];
        if (b[i] > 1) not_ones.insert(i);
    }

    vector<int> mynext(n);
    for (int i = 0; i < n; i++) {
        mynext[i] = (i + b[i]) % n;
    }

    int ops = 0; 
    int i = 0; 
    while (!not_ones.empty()) {
        int next_i; 
        if (b[i] == 1) {
            next_i = mynext[i]; 
            ops += (next_i - i + n) % n; 
        }
        else {
            next_i = (i + b[i]) % n; 
            ops++; 
        }

        if (b[i] == 2) {
            not_ones.erase(not_ones.lower_bound(i));
            auto next = not_ones.upper_bound(i);
            if (next == not_ones.end()) mynext[i] = *not_ones.begin(); 
            else mynext[i] = *next;
        }
        b[i] = max(b[i]-1, 1);
    
        i = next_i; 
    }

    cout << (i + JUMPS - ops) % n + 1 << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; cin >> t; 
    while(t--)
        solve();
}