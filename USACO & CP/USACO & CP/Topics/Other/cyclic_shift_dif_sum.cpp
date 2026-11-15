// https://prachub.com/coding-questions/sorted-sums-of-absolute-differences-over-all-cyclic-shifts-of-an-array
#include <bits/stdc++.h>
using namespace std; 
#define all(x) x.begin(), x.end()

class Solution {
public:
    vector<int> cyclic_shift_diff_sums(const vector<int>& nums1, const vector<int>& nums2) {
        int N = nums1.size();
        vector<int> p(N), t(N); // p[i] = pos of i in nums1, t[i] = pos of i in nums2
        vector<int> ans(N); 

        for (int i = 0; i < N; i++) {
            p[nums1[i]-1] = t[nums2[i]-1] = i; 
        }

        int sum = 0,
        inc = 0, // # (p[i] >= t[i])
        dec = 0; // # (p[i] < t[i])
        vector<int> id_shifts(N+1), di_shifts(N+1), jumps(N+1);
        for (int i = 0; i < N; i++) {
            sum += abs(p[i] - t[i]);
            inc += p[i] >= t[i];
            dec += p[i] < t[i];

            id_shifts[N - p[i] - 1]++; 
            di_shifts[(t[i] - p[i] + N+1) % N]++; 
            jumps[N - p[i] - 1] += abs(0 - i) - abs(N - i);
        }

        ans[0] = sum; 
        for (int i = 0; i < N-1; i++) {
            sum += inc - dec + jumps[i];
            ans[i+1] = sum;

            inc += di_shifts[i+1] - id_shifts[i+1]; 
            dec += id_shifts[i+1] - di_shifts[i+1]; 
        }

        return ans; 
    }
};

int main() {
    Solution s; 
    vector<int> v = s.cyclic_shift_diff_sums({5, 1, 3, 4, 2}, {1, 2, 3, 4, 5});
}
