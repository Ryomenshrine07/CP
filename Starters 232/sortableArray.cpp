#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin>>n;
    vector<int> a(n);
    for(int i=0;i<n;++i){
       cin>>a[i];
    }
    vector<int> s(n);
    s[n-1]=n-1;
    for(int i=n-2;i>=0;--i){
        if(a[i]<=a[i+1])s[i]=s[i+1];
        else s[i]=i;
    }
    vector<int> P(n);
    P[n-1]=n-1;
    for(int i=n-2;i>=0;--i){
        if(a[i]>=a[i+1])P[i]=P[i+1];
        else P[i]=i;
    }
    long long ans = 0;
    for(int L=0;L<n;++L){
        int maxR=s[P[L]];
       ans+=(maxR-L+1);
    }
    cout<<ans<<endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    solve();
    return 0;
}