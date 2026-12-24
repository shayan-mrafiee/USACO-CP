#include <bits/stdc++.h>
using namespace std; 
using ll = long long;
#define all(x) x.begin(), x.end()

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    vector<int> b(N);

    for (int& i : b) cin >> i; 

    stack<int> st; 
    ll ans = 0; 
    for (int i = N-1; i >= 0; i--) {
        while (!st.empty()) {
            int j = st.top(); 
            ans += j - i + 1; 
            if (b[j] <= b[i]) st.pop();
            else break; 
        }
        st.push(i);
    }

    cout << ans << "\n";
}