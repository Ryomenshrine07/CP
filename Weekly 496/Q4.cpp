#include <vector>
#include <algorithm>

using namespace std;

class Solution {
    const long long INF = 1e16; 

public:
    long long minOperations(vector<int>& nums, int k) {
        int n = nums.size();
        if (k == 0) return 0;
        if (k > n / 2) return -1;
        auto getCost = [&](int i) {
            long long left = nums[(i - 1 + n) % n];
            long long right = nums[(i + 1) % n];
            return max(0LL, max(left, right) + 1 - (long long)nums[i]);
        };
        auto solve = [&](bool isPeak) {
            vector<long long> dp0(k + 1, INF);
            vector<long long> dp1(k + 1, INF);

            if (!isPeak) {
                dp0[0] = 0;
            } else {
                dp1[1] = getCost(0);
            }

            for (int i = 1; i < n; ++i) {
                vector<long long> nDp0(k + 1, INF);
                vector<long long> nDp1(k + 1, INF);
                for (int j = 0; j <= k; ++j) {
                    nDp0[j] = min(dp0[j], dp1[j]);
                    if (j > 0) {
                        if (isPeak && i == n - 1) {
                            nDp1[j] = INF;
                        } else {
                            if (dp0[j - 1] != INF) {
                                nDp1[j] = dp0[j - 1] + getCost(i);
                            }
                        }
                    }
                }
                dp0 = nDp0;
                dp1 = nDp1;
            }
            return min(dp0[k], dp1[k]);
        };
        long long res1 = solve(false);
        long long res2 = solve(true);
        long long ans = min(res1, res2);

        return (ans >= INF) ? -1 : ans;
    }
};