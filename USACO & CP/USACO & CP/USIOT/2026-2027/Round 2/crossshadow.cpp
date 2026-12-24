#include <bits/stdc++.h>

using namespace std;
using ll = long long; 


int main() {
    int R, C; cin >> R >> C;
    vector<vector<ll>> B(R, vector<ll>(C));

    ll sum = 0; 

    for (vector<ll>& v : B) {
        for (ll& i : v) {
            cin >> i; 
            sum += i;
        }
    }

    sum /= 1LL * (R-1) * (C-1);

    vector<ll> row_sum(R), col_sum(C);

    for (int r = 0; r < R; r++) {
        ll k = 0; 
        for (int c = 0; c < C; c++) {
            k += B[r][c];
        }

        if (k % (C-1) != 0) return (cout << "-1\n", 0);  

        row_sum[r] = sum - k/(C-1); 
    }

    for (int c = 0; c < C; c++) {
        ll k = 0; 
        for (int r = 0; r < R; r++) {
            k += B[r][c];
        }

        if (k % (R - 1) != 0) return (cout << "-1\n", 0); 

        col_sum[c] = sum - k/(R-1); 
    }

    vector<vector<ll>> A(R, vector<ll>(C));

    ll check_sum = 0; 
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            A[r][c] = B[r][c] - sum + row_sum[r] + col_sum[c];
            if (A[r][c] < 0 || A[r][c] > 1000000LL) return (cout << "-1\n", 0);
            check_sum += A[r][c];
        }
    }

    if (check_sum != sum) return (cout << "-1\n", 0);

    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            cout << A[r][c] << " \n"[c == C-1]; 
        }
    }
}