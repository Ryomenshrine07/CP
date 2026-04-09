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

bool samePair(int a, int b){
    return a % 2 == 0 && b % 2 == 0; 
}

bool evenOdd(int a, int b){
    return ((a % 2 == 0 && b % 2 != 0) || (a % 2 != 0 && b % 2 == 0));
}

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;cin>>n;vector<int>arr(n);
        for(int i=0;i<n;i++)cin>>arr[i];
        bool f = false, s = false, pair = false;
        for(int i=1;i<n-1;i++){
            if(evenOdd(arr[i-1],arr[i]) && evenOdd(arr[i+1],arr[i])){
                f = true;break;
            }
        }
        sort(arr.begin(), arr.end());
        for(int i=1;i<n-1;i++){
            if(samePair(arr[i-1], arr[i]) && samePair(arr[i+1], arr[i])) pair = true;
            if(evenOdd(arr[i-1], arr[i]) && evenOdd(arr[i+1], arr[i])) s = true;
        } 
        if(f && s && !pair) cout<<"YES"<<endl;
        else cout<<"NO"<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}