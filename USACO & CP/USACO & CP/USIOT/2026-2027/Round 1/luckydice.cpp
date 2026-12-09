#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0); 

    int N; cin >> N; 
    int wins = 0, losses = 0, draws = 0; 
    for (int i = 0; i < N; i++) {
        int A, B, C, D; cin >> A >> B >> C >> D; 

        if (A == B && C != D) {
            wins++; 
        }
        else if (A != B && C == D) {
            losses++; 
        }
        else if (10 * min(A, B) + max(A, B) > 10 * min(C, D) + max(C, D)) {
            wins++; 
        }
        else if (10 * min(A, B) + max(A, B) < 10 * min(C, D) + max(C, D)) {
            losses++; 
        }
        else draws++; 
    }

    cout << wins << " " << losses << " " << draws << "\n";
}