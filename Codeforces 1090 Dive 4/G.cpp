#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;
const int MOD = 676767677;

void solve() {
    int n, m;
    cin>>n>>m;
    vector<int> b(n);
    vector<int> freq(m, 0);
    for(int i=0;i<n;i++){
        cin>>b[i];
        freq[b[i]]++;
    }
    vector<int> pref(m);
    pref[0]=freq[0];
    for(int i=1;i<m;i++){
        pref[i]=pref[i-1]+freq[i];
    }
    ll ans = 1;
    for(int i=0;i<n;i++){
        if(b[i]==0)continue;
        int t=b[i];
        int nb=1e9;
        if(i>0)nb=min(nb,b[i-1]);
        if(i<n-1)nb=min(nb,b[i+1]);
        if(nb>=t){
            ans=0;
            break;
        }
        ll choices = 0;
        if(nb<t-1){
            int nt1=pref[t-1];
            int nt2=(t>=2)?pref[t-2]:0;
            choices=nt1-nt2;
        }else{
            choices=pref[t-1];
        }
        ans=(ans*(choices%MOD))%MOD;
    }
    cout<<ans<<"\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin>>t;
    while(t--){
        solve();
    }
    return 0;
}