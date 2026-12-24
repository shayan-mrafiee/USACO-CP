#include <bits/stdc++.h>
using namespace std;

enum State {
    False, Mixed, True
};

int N; 
vector<State> st; 

void update(int l, int r, State desired, int v = 0, int tl = 0, int tr = N) {
    if (l > tr || r < tl) return; 
    if (l <= tl && tr <= r) {
        st[v] = desired; 
        return; 
    } 

    int tm = (tl + tr)/2; 
    update(l, r, desired, 2*v+1, tl, tm);
    update(l, r, desired, 2*v+2, tm+1, tr);

    st[v] = (st[2*v+1] != st[2*v+2]) ? Mixed : st[2*v+1];
}

bool get(int i, int v = 0, int tl = 0, int tr = N) {
    if (tl <= i && i <= tr && st[v] != Mixed) 
        return st[v] == True; 

    int tm = (tl + tr)/2;
    if (i <= tm) {
        return get(i, 2*v+1, tl, tm);
    }
    return get(i, 2*v+2, tm+1, tr);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    cin >> N; 
    vector<int> p(N);
    st.resize(4*(N+1));

    for (int& i : p)
        cin >> i; 

    /**
     * i between l and r 
     * lo for [i, r-1]
     * hi for [l, i-1]
     */
    set<int> s = {0, N+1};
    vector<int> dif_array(N+1);

    for (int i : p) {
        auto it = s.lower_bound(i);
        int r = *it; it--; 
        int l = *it;

        if (get(i)) {
            dif_array[i]++;
            dif_array[r]--;

            update(i, r-1, False);
        }

        update(l, i-1, True);
        
        s.insert(i);
    }

    cout << dif_array[0] << "\n"; 
    for (int i = 1; i <= N; i++) {
        cout << (dif_array[i] += dif_array[i-1]) << "\n";
    }
}