#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<int> countGoodIntegers(int n) {
        vector<int> sum;
        for (long long a = 1; a * a * a <= n; ++a) {
            long long a3 = a * a * a;
            for (long long b = a; ; ++b) {
                long long val = a3 + (b * b * b);
                if (val > n) break;
                
                sum.push_back((int)val);
            }
        }
        sort(sum.begin(), sum.end());
        vector<int> ans;
        int i = 0;
        int t = sum.size();

        while (i < t) {
            int currentVal = sum[i];
            int count = 0;
            while (i < t && sum[i] == currentVal) {
                count++;
                i++;
            }
            if (count >= 2) {
                ans.push_back(currentVal);
            }
        }

        return ans;
    }
};

int main() {
    Solution sol;
    int n = 4104;
    vector<int> ans = sol.countGoodIntegers(n);

    cout << "[";
    for (int i = 0; i < ans.size(); ++i) {
        cout << ans[i] << (i == ans.size() - 1 ? "" : ",");
    }
    cout << "]" << endl;

    return 0;
}