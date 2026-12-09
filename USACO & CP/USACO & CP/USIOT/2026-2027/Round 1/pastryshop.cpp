#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0); 

    int N, K; cin >> N >> K;
    vector<int> P(N);

    for (int& i : P) cin >> i; 

    sort(all(P));

    if (K == N) {
        return (cout << "0\n", 0); 
    }

    int ans = P.back() - P[0];
    int l = 0, r = N - K - 1; 
    while (r < N) {
        ans = min(ans, P[r] - P[l]);
        r++; l++; 
    }

    cout << ans << "\n"; 
}