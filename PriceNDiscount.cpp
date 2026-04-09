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

int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

int dfs(vector<vector<vector<int>>> &dp ,vector<int>&price, vector<int> &dis, int idx, int gc, bool coup){
    if(idx == price.size()){
        return gc;
    }
    if(dp[idx][gc][coup] != -1) return dp[idx][gc][coup];
    int takeCoup = 0;
    int takePrice = dfs(dp, price, dis, idx + 1, gcd(gc, price[idx]), coup);
    if(!coup) takeCoup = dfs(dp, price, dis, idx + 1, gcd(gc, dis[idx]), true);
    int leave = dfs(dp, price, dis, idx + 1, gc, coup);

    return dp[idx][gc][coup] = max(takePrice, max(takeCoup, leave));
}

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;cin>>n;
        vector<int> price(n);
        vector<int> dis(n);
        for(int i=0;i<n;i++) cin>>price[i];
        for(int i=0;i<n;i++) cin>>dis[i];
        int maxEle = *max_element(price.begin(), price.end());
        // Max element here won't work as dimension because
        // gcd(gc ,some number) may be >= max element [Greatest common divisor]
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(maxEle+1, vector<int>(2, -1)));
        int ans = dfs(dp ,price, dis, 0, 0, false);
        cout<<ans<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}