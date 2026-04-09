#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    long long minimumOperations(vector<int>& nums) {
        int n = nums.size();
        auto getCost = [&](int i) -> long long {
            long long left = nums[i - 1];
            long long right = nums[i + 1];
            return max(0LL, max(left, right) + 1 - nums[i]);
        };

        if (n % 2 == 1) {
            long long cost = 0;
            for (int i = 1; i < n - 1; i += 2) {
                cost += getCost(i);
            }
            return cost;
        }else{
            int peak = (n - 2) / 2;
            vector<long long> pre(peak + 1, 0);
            for (int i = 1; i <= peak; ++i) {
                pre[i] = pre[i - 1] + getCost(2 * i - 1);
            }
            vector<long long> suf(peak + 1, 0);
            for (int i = 1; i <= peak; ++i) {
                suf[i] = suf[i - 1] + getCost(n - 2 * i);
            }
            long long ans = -1;
            for (int i = 0; i <= peak; ++i) {
                long long currCost = pre[i] + suf[peak - i];
                if (ans == -1 || currCost < ans) {
                    ans = currCost;
                }
            }
            return ans;
        }
    }
};