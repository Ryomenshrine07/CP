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


void printSorted(vector<long long> &a) {
    sort(a.begin(), a.end());
    for (long long num : a)
        cout << num << " ";
}
void printasitis(vector<long long>&a){
    for(long long num: a){
        cout<<num<<" ";
    }
}

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;cin>>n;
        vector<long long>a(n);
        for(int i=0;i<n;i++)cin>>a[i];
        int ne=0,no=0;
        for(auto &num : a){
            if(num % 2 == 0) ne++;
            else no++;
        }
        if(ne == 0 || no == 0){
            printasitis(a);
        }else{
            printSorted(a);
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