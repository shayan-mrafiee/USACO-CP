#include <bits/stdc++.h>
using namespace std; 
using ll = long long; 
const int MAXN = 2e5; 

vector<int> bit; 

void update(int i, int d) {
    while (i < bit.size()) {
        bit[i] += d; 
        i |= i+1; 
    }
}

int get(int r) {
    int res = 0; 
    while (r >= 0) {
        res += bit[r]; 
        r = (r & (r+1)) - 1;
    }

    return res; 
}

void solve() {
    int N; cin >> N; 
    vector<int> p(N), pos(N); 

    for (int i = 0; i < N; i++) {
        cin >> p[i]; 
        pos[--p[i]] = i; 
    }

    vector<ll> f(N), g;
    g.reserve(N);

    ll sum = 0,
    inc = 0, // # (p[i] >= i)
    dec = 0; // # (p[i] < i)
    vector<int> id_shifts(N), di_shifts(N), jumps(N);
    for (int i = 0; i < N; i++) {
        sum += abs(pos[i] - i);
        inc += pos[i] >= i;
        dec += pos[i] < i;

        id_shifts[N - pos[i] - 1]++;

        if ((i - pos[i] + N) % N - 1 >= 0)
            di_shifts[(i - pos[i] + N) % N - 1]++;
        jumps[N - pos[i] - 1] += i - (N - i);
    }

    f[0] = sum / 2; 
    for (int i = 0; i < N-1; i++) {
        sum += inc - dec + jumps[i];
        f[i+1] = sum / 2;

        inc += di_shifts[i] - id_shifts[i]; 
        dec += id_shifts[i] - di_shifts[i]; 
    }

    bit.assign(N, 0);
    ll g0 = 0; 
    for (int i = N-1; i >= 0; i--) {
        g0 += get(p[i]); 
        update(p[i], 1);
    }
    g.push_back(g0);

    for (int i = N-1; i >= 1; i--) {
        g.push_back(g.back() + -N + 2 * p[i] + 1);
    }

    int K = 0; 
    vector<int> ans; 

    for (int s = 0; s < N; s++) {
        if (g[s] <= f[s]) {
            K++; 
            ans.push_back(s);
        }
    }

    cout << K << "\n";
    for (int i = 0; i < K; i++) {
        cout << ans[i]; 
        if (i < K-1) cout << " "; 
    }
    cout << "\n"; 
}

int main() {
    int T; cin >> T; 
    while (T--) {
        solve(); 
    }
}