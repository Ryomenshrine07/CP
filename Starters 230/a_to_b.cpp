#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

bool is_uniform(const string& s) {
    for(int i=1;i<s.length();++i){
        if(s[i]!=s[0]){
            return false;
        }
    }
    return true;
}
void solve() {
    int n;
    cin>>n;
    string a,b;
    cin>>a>>b;
    if(a==b){
        cout<<0<<"\n";
        return;
    }
    if(is_uniform(a)||is_uniform(b)){
        cout<<1<<"\n";
    } else {
        cout<<0<<"\n";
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