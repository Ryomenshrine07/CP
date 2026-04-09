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


int N = 1e5, top = -1;

int minOperations(vector<int> & a){
    int op = 0;
    top = -1;
    int st[N];
    for(int &x : a){
        while(top != -1 && st[top] > x){
            top--;
        }
        if(top == -1 || st[top] < x){
            if(x > 0){
                op++;
            }
            st[++top] = x;
        }
    }
    return op;
}

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;cin>>n;
        vector<int> a(n);
        for(int i=0;i<n;i++) cin>>a[i];
        int ans =minOperations(a);
        cout<<ans<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}