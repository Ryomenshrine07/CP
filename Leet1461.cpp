#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <map>
#include <set>
#include <queue>
#include <stack>
#include <unordered_map>
using namespace std;

using ll = long long;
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

bool hasAllCodes(string s, int k) {

    int n = 1 << k;
    unordered_map<string, bool> mp;
    for(int mask = 0; mask < n; mask++){
        string binary = "";
        for(int i=k-1; i>=0; i--){
            binary += (((mask >> i) & 1) + '0');
        }
        mp[binary] = false;
    }
    for(int i=0;i<s.size()-k;i++){
        string sub = s.substr(i,k);
        if(mp.find(sub) != mp.end()) mp[sub] = true;
    }

    for(auto &p: mp){
        if(!p.second) return false;
    }
    return true;
}

void solve() {
    // int t;
    // cin >> t;
    // while (t--) {
        
    // }
    auto ans = hasAllCodes("0110", 2);
    cout<<ans<<endl;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}