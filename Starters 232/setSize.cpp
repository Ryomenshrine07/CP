#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

void solve() {
    int n, q;
    cin>>n>>q;
    vector<ll> a(n);
    for(int i=0;i<n;++i){
        cin>>a[i];
    }
    sort(a.begin(),a.end());
    a.erase(unique(a.begin(),a.end()),a.end());
    int k=a.size();
    vector<ll> gaps;
    for(int i=0;i<k-1;++i){
        gaps.push_back(a[i+1]-a[i]);
    }
    sort(gaps.begin(),gaps.end());
    int m=gaps.size();
    vector<ll> pref(m + 1, 0);
    for(int i=0;i<m;++i){
        pref[i+1]=pref[i]+gaps[i];
    }
    while(q--){
        ll X;
        cin>>X;
        if(k==0){
            cout<<0<<"\n";
            continue;
        }
        int idx=lower_bound(gaps.begin(),gaps.end(),X)-gaps.begin();
        ll ans=X+pref[idx]+(ll)(m-idx)*X;
        cout<<ans<<"\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    solve();
    return 0;
}