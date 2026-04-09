#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;
bool check(int m){
    if(m<=0)return false;
    bool div2=(m%2==0);
    bool div5=(m%5==0);
    return (div2 ^ div5);
}

void solve() {
    int n;
    cin>>n;
    int diff=0;
    while(true){
        if(n-diff>=1&&check(n-diff)){
            cout<<diff<<endl;
            return;
        }
        if(check(n+diff)){
            cout << diff << endl;
            return;
        }
        diff++;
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