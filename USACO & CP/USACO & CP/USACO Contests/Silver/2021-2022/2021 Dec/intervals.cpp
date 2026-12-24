#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

int main() {
    cin.tie(0)->sync_with_stdio(0);
    
    int N, M; cin >> N >> M; 
    vector<int> ocr_a(M+1), ocr_b(M+1);

    for (int i = 0; i < N; i++) {
        int a, b; cin >> a >> b; 
        ocr_a[a]++;
        ocr_b[b]++;
    }

    vector<ll> ans(2*M+2);
    for (int i = 0; i <= M; i++) {
        for (int j = 0; j <= M; j++) {
            ans[i+j] += 1LL * ocr_a[i] * ocr_a[j];
            ans[i+j+1] -= 1LL * ocr_b[i] * ocr_b[j];
        }
    }

    for (int k = 0; k <= 2*M; k++) {
        if (k) ans[k] += ans[k-1];
        cout << ans[k] << "\n";
    }
}