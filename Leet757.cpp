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

int execute(vector<int> i, int& fi, int& se){
    if(fi >= i[0] && se <= i[1]) return 0; 
    if(se >= i[0] && se == i[1]) { fi = i[1] - 1; return 1;}
    if(se >= i[0]) { fi = se; se = i[1]; return 1;}
    fi = i[1] - 1; se = i[1]; return 2;
}

int intersectionSizeTwo(vector<vector<int>>& intervals){
    sort(intervals.begin(), intervals.end(), 
        [](const vector<int>& a, const vector<int>& b){
            return a[1] < b[1]; 
        });
    int fi = -1, se = -1, res = 0;
    for(auto& i:intervals){
        res += execute(i, fi, se);
    }
    return res;
}

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;cin>>n;
        vector<vector<int>>a(n,vector<int>(2));
        for(int i=0;i<n;i++){
            cin>>a[i][0];
            cin>>a[i][1];
        }
        int ans = intersectionSizeTwo(a);
        cout<<ans<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}