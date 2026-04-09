#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<string> readBinaryWatch(int turnedOn) {
        vector<string> result;
        for(int h = 0; h < 12; h++){
            for(int m = 0; m < 60; m++){
                if (__builtin_popcount(h) + __builtin_popcount(m) == turnedOn) {
                    string time = to_string(h) + ":";
                    if (m < 10) time += "0";
                    time += to_string(m);
                    result.push_back(time);
                }
            }
        }
        return result;
    }
};

// Test driver
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    Solution sol;
    
    // Test case 1
    int turnedOn1 = 1;
    vector<string> result1 = sol.readBinaryWatch(turnedOn1);
    cout << "turnedOn = " << turnedOn1 << "\nOutput: [";
    for (int i = 0; i < result1.size(); i++) {
        cout << "\"" << result1[i] << "\"";
        if (i < result1.size() - 1) cout << ",";
    }
    cout << "]\n\n";
    
    // Test case 2
    int turnedOn2 = 9;
    vector<string> result2 = sol.readBinaryWatch(turnedOn2);
    cout << "turnedOn = " << turnedOn2 << "\nOutput: [";
    for (int i = 0; i < result2.size(); i++) {
        cout << "\"" << result2[i] << "\"";
        if (i < result2.size() - 1) cout << ",";
    }
    cout << "]\n";
    
    return 0;
}
