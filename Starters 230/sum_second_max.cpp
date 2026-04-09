#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

typedef long long ll;

void solve() {
    int N;
    cin>>N;
    vector<int> pos(N+1);
    for(int i=1;i<=N;++i){
        int val;
        cin>>val;
        pos[val] = i;
    }
    vector<int> prv(N+2);
    vector<int> nxt(N+2);
    iota(prv.begin(),prv.end(),-1);
    iota(nxt.begin(),nxt.end(),1);
    ll ans = 0;
    for(int v=1;v<=N;++v){
        int i=pos[v];
        int L1=prv[i];
        int R1=nxt[i];
        int L2=(L1>=1)?prv[L1]:0;
        int R2=(R1<=N)?nxt[R1]:N+1;
        ll cnt = 0;
        if(L1>=1){
            cnt+=(ll)(L1-L2)*(R1-i);
        }
        if(R1<=N){
            cnt+=(ll)(i-L1)*(R2-R1);
        }
        ans+=cnt*v;
        if(L1>=0)nxt[L1]=R1;
        if(R1<=N+1)prv[R1]=L1;
    }
    cout<<ans<<"\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        solve();
    }
    return 0;
}