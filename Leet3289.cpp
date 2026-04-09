#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*

    Find the two duplicate numbers



*/

// Small Observations
/*


    nums[i] < n
    So we can use frequency array


*/

// Thoughts
/*






*/



void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;cin>>n;
        vector<int>a(n);
        for(int i=0;i<n;i++) cin>>a[i];
        int max = *max_element(a.begin(), a.end());
        vector<int> freq(max+1,0);
        for(auto &num : a){
            freq[num]++;
        }
        vector<int>ans;
        for(int i=0;i<freq.size();i++){
            if(ans.size() == 2) break;
            if(freq[i] > 1) ans.push_back(i);
        }
        cout<<ans[0]<<" "<<ans[1]<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}