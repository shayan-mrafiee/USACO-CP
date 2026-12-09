#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

struct SegmentTree {
    int N; 
    vector<ll> st; 
    
    SegmentTree(int N) : N(N) {
        st = vector<ll>(4*N); 
    }
    
    SegmentTree(const vector<ll> &a) : N((int) a.size()) {
        st = vector<ll>(4*N);
        build(a, 0, 0, N-1); 
    }
    
    void build(const vector<ll> &a, int v, int tl, int tr) {
        if (tl == tr) {
            st[v] = a[tl]; 
        }
        else {
            int tm = (tl + tr) / 2; 
            build(a, 2*v+1, tl, tm); 
            build(a, 2*v+2, tm+1, tr); 
            st[v] = gcd(st[2*v+1], st[2*v+2]); 
        }
    }
    
    void update(int i, ll val, int v, int tl, int tr) {
        if (tl == tr) {
            st[v] = val; 
            return; 
        }
        
        int tm = (tl + tr) / 2; 
        if (i <= tm)
            update(i, val, 2*v+1, tl, tm); 
        else
            update(i, val, 2*v+2, tm+1, tr); 
        
        st[v] = gcd(st[2*v+1], st[2*v+2]);
    }
    
    void update(int i, ll val) {
        update(i, val, 0, 0, N-1); 
    }
    
    ll get_max(int l, int r, int v, int tl, int tr) {
        if (l > tr || r < tl) return 0; 
        if (l <= tl && r >= tr) return st[v] * (tr - tl + 1); 
        
        int tm = (tl + tr) / 2; 
        return get_max(l, r, 2*v+1, tl, tm) + get_max(l, r, 2*v+2, tm+1, tr); 
    }
    
    ll get_max(int l, int r) {
        return get_max(l, r, 0, 0, N-1); 
    }
};

void solve() {
    
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; cin >> t; 
    while(t--)
        solve();
}