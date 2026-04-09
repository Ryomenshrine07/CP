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



long long maximumProfit(vector<int>& prices, int k) {
    int n = prices.size();
    const long long NEG = LLONG_MIN / 4;
    vector<long long> flat(k + 1, NEG);
    vector<long long> shortP(k + 1, NEG);
    vector<long long> longP(k + 1, NEG);
    flat[0] = 0;
    for(int &price: prices){
        vector<long long> prevFlat = flat;
        for(int t=k;t>= 1;--t){
            if(longP[t - 1] != NEG) flat[t] = max(flat[t], longP[t - 1] + price);
            if(shortP[t - 1] != NEG) flat[t] = max(flat[t], shortP[t - 1] - price);
        }
        for(int t=0;t<=k;++t){
            if(prevFlat[t] != NEG){
                longP[t] = max(longP[t], prevFlat[t] - price);
                shortP[t] = max(shortP[t], prevFlat[t] + price);
            }
        }
    }
    return *max_element(flat.begin(), flat.end());
}


void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n,k;cin>>n>>k;
        vector<int>prices(n);
        for(int i=0;i<n;i++)cin>>prices[i];
        long long ans = maximumProfit(prices, k);
        cout<<ans<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}