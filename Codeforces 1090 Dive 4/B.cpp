#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
void solve(){
    long long sum = 0;
    long long maxV = -100; 
    for(int i=0;i<7;++i){
        long long val;
        cin>>val;
        sum+=val;
        if(val>maxV){
            maxV = val;
        }
    }
    cout<<(2*maxV)-sum<<"\n";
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