#include <iostream>

using namespace std;
void solve(){
    int x;
    cin>>x;
    if(x<67){
        cout<<x+1<<"\n";
    }else{
        cout<<67<<"\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    if(cin>>t){
        while(t--){
            solve();
        }
    }
    return 0;
}