#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*





*/

// Small Observations
/*





*/

// Thoughts
/*






*/

bool allOne(long long n) {
    while (n > 0){
        if (n % 10 != 1) return false;
        n /= 10;
    }
    return true;
}


void solve() {
    vector<long long> nums;
    int i = 0;
    while(i < LLONG_MAX){
        i = i * 10 + 1;
        nums.push_back(i);
    }
    for(auto &n : nums) {
        cout<<n << " ";
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}