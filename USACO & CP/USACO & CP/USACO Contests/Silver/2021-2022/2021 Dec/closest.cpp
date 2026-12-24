#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define all(x) x.begin(), x.end()
#define p first
#define t second

// your length < len(interval)/2

int main() {
    cin.tie(0)->sync_with_stdio(0);
    
    int K, M, N; cin >> K >> M >> N; 
    vector<pair<int, int>> patches(K+M); 

    for (int i = 0; i < K; i++) {
        cin >> patches[i].p >> patches[i].t; 
    }
    
    for (int i = K; i < M+K; i++) {
        cin >> patches[i].p;
        patches[i].t = -1;
    }

    sort(all(patches));

    priority_queue<ll> pq; 

    auto process_interval = [&](const vector<pair<int, int>>& interval, const int max_length) {
        int l = 0, r = 0; 
        ll cur_sum = 0, best_sum = 0; 
        while (l <= r && r < interval.size()) {
            if (interval[r].first - interval[l].first < max_length) {
                cur_sum += interval[r++].second;
            }
            else {
                best_sum = max(best_sum, cur_sum);
                cur_sum -= interval[l++].second;
            }
        }

        best_sum = max(best_sum, cur_sum);
        ll total_sum = accumulate(all(interval), 0LL, [](const ll& sum, const pair<int, int>& next) { return sum + next.second; });
        
        pq.push(best_sum);
        pq.push(total_sum - best_sum);
    };


    int prev_bound = -1e9; 
    vector<pair<int, int>> interval; interval.reserve(K);
    for (auto [p, t] : patches) {
        if (t == -1) {
            int max_length = (p - prev_bound + 1) / 2; 
            prev_bound = p; 
            process_interval(interval, max_length);
            interval.clear();
        }
        else {
            interval.emplace_back(p, t);
        }
    }

    pq.push(accumulate(all(interval), 0LL, [](const ll& sum, const pair<int, int>& next) { return sum + next.second; }));

    ll ans = 0; 
    for (int i = 0; i < N && !pq.empty(); i++) {
        ans += pq.top(); 
        pq.pop(); 
    }

    cout << ans << "\n";
}