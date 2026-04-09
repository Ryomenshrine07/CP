#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*

There are given four sides a,b,c and d
you need to check weather they form a square or not


*/

// Small Observations
/*


*/

// Thoughts
/*

    It is a square if all sides are equal

*/



void solve() {
    int t;
    cin >> t;
    while (t--) {
        int a,b,c,d;cin>>a>>b>>c>>d;
        if(a == b && b == c && c == d){
            cout<<"YES";
        }else{
            cout<<"NO";
        }
        cout<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}