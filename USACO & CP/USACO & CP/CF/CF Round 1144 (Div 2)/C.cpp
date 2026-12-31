#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

vector<pair<int, int>> st; // (min, max)
int n; 

void build(vector<pair<int, int>>& a, int v = 0, int tl = 0, int tr = n-2) {
    st.resize(4 * (n-1));
    if (tl == tr) {
        st[v] = {min(a[tl].first, a[tl].second), max(a[tl].first, a[tl].second)};
        return; 
    }

    int tm = (tl + tr)/2;
    build(a, 2*v+1, tl, tm);
    build(a, 2*v+2, tm+1, tr);
    st[v].first = min(st[2*v+1].first, st[2*v+2].first);
    st[v].second = max(st[2*v+1].second, st[2*v+2].second);
}

void update(int p, pair<int, int> val, int v = 0, int tl = 0, int tr = n-2) {
    if (tl == tr) {
        st[v] = {min(val.first, val.second), max(val.first, val.second)};
        return; 
    }

    int tm = (tl + tr)/2; 
    if (p <= tm) 
        update(p, val, 2*v+1, tl, tm);
    else    
        update(p, val, 2*v+2, tm+1, tr);

    st[v].first = min(st[2*v+1].first, st[2*v+2].first);
    st[v].second = max(st[2*v+1].second, st[2*v+2].second);
}

int find(int x, int v = 0, int tl = 0, int tr = n-2) {
    if (!(st[v].first <= x && x <= st[v].second)) 
        return -1; 

    if (tl == tr) {
        return tl+1; 
    }

    int tm = (tl + tr)/2;

    if (st[2*v+1].first <= x && x <= st[2*v+1].second) {
        int i = find(x, 2*v+1, tl, tm);
        if (i != -1) return i; 
    }

    return find(x, 2*v+2, tm+1, tr);
}

void solve() {
    int q; cin >> n >> q;
    vector<pair<int, int>> pairs(n-1);

    for (int i = 0; i < n; i++) {
        int a; cin >> a; 
        if (i) pairs[i-1].second = a; 
        if (i < n-1) pairs[i].first = a; 
    }

    build(pairs);

    while (q--) {
        int type; cin >> type; 

        if (type == 1) {
            int p, v; cin >> p >> v; 
            p--; 

            if (p) {
                pairs[p-1].second = v; 
                update(p-1, pairs[p-1]);
            }
            if (p < n-1) {
                pairs[p].first = v; 
                update(p, pairs[p]);
            }
        }
        else {
            int x; cin >> x; 
            cout << find(x) << "\n";
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; cin >> t; 
    while(t--)
        solve();
}