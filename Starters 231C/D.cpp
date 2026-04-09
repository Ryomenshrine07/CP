#include <iostream>

using namespace std;

typedef long long ll;

void solve() {
    ll n, m;
    cin>>n>>m;
    if(m<=n){
        if(m==1){
            cout<<"1 2"<<endl;
        }else{
            cout<<"1 "<<m<<endl;
        }
        return;
    }
    for(int k=2;k<=31;++k){
        ll l=(1LL<<k)-1;
        if(l>m)break; 
        ll x=m%l;
        if(x==0)x=l;
        if(x<n){
            ll d=(m-x)/l;
            if(x+d<=n){
                cout<<x<<" "<<x+d<<endl;
                return;
            }
        }
    }
    cout<< -1<<endl;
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