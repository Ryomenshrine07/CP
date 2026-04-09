

#include <iostream>

using namespace std;
void solve() {
    int n;
    cin>>n;
    for(int i=0;i<n;++i){
        int s=i+1;
        int l=3*n-2*i;
        int m=3*n-2*i-1;
        cout<<s<<" "<< m<<" "<<l<<(i==n-1?"":" ");
    }
    cout<<"\n";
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