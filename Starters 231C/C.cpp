#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve() {
    int n;
    cin>>n;
    vector<int> b(n);
    for(int i=0;i<n;++i){
        cin>>b[i];
    }
    sort(b.begin(), b.end());
    int M=b[n-1];
    bool avail=true;
    for(int i=0;i<n-1;++i){
        if(b[i]==b[i+1]){
            if(b[i]<M){
                avail=false;
                break;
            }
        }
    }
    if(avail){
        cout<<"Yes"<<endl;
    }else{
        cout<<"No"<<endl;
    }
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