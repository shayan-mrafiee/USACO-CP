#include <bits/stdc++.h>

using namespace std;
using ll = long long; 
#define all(x) x.begin(), x.end()

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N; 
    vector<int> A(N);

    map<int, int> ocr; 

    for (int& i : A) {
        cin >> i; 
        ocr[i]++; 
    }

    vector<pair<int, int>> v(all(ocr));
    for (int i = 0; i < v.size()-1; i++) {
        auto [a, b] = v[i];
        auto [c, d] = v[i+1];
        
    }
}