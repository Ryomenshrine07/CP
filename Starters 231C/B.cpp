#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve() {
    int n, k;
    cin>>n>>k;
    vector<int> a(n),b(n);
    for(int i=0;i<n;++i)cin>>a[i];
    for(int i=0;i<n;++i)cin>>b[i];
    int maxV = 0;
    for(int i=0;i<n;++i){
        for(int j=i+1;j<n;++j){
            int c1=a[i],c2=a[j];
            int cMin=min(c1,c2);
            int cMax=max(c1,c2);
            int dis=min(cMax/2,100);
            int t=cMin+(cMax-dis);
            if(t<=k){
                maxV=max(maxV,b[i]+b[j]);
            }
        }
    }
    cout<<maxV<<endl;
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