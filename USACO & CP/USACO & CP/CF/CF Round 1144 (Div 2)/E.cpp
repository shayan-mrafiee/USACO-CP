#include <bits/stdc++.h>

using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()

void solve() {
    int n; cin >> n; 

    queue<int> q1, qn; 

    for (int i = 1; i <= n; i++) {
        q1.push(i);
        qn.push(i);
    }

    while (!q1.empty() && qn.size() > 1) {
        if (q1.front() == qn.front()) {
            q1.push(q1.front()); q1.pop();
        }
        if (q1.front() == qn.front()) {
            q1.pop(); continue; 
        }

        cout << "? " << q1.front() << " " << qn.front() << endl; 
        bool b; cin >> b; 

        (b ? q1 : qn).pop(); 
    }

    cout << "! " << qn.front() << endl; 
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; cin >> t; 
    while(t--)
        solve(); 
}