#include <iostream>
#include <vector>

using namespace std;

void solve(int temp) {
    int x,y;
    cin>>x>>y;
    if(temp==2)x++;
    int n=x+y;
    if(n%2==1){
        if(y>=x+1){
            cout<<"YES\n";
            for(int i=1;i<=x;++i){
                int p=2*i;
                int c=2*i+1;
                cout<<1<<" "<<p<<"\n";
                cout<<p<<" "<<c<<"\n";
            }
            for(int i=2*x+2;i<=n;++i){
                cout<<1<<" "<<i<<"\n";
            }
        }else{
            cout<<"NO\n";
        }
    }else{
        if(x>=1&&y>=x){
            cout<<"YES\n";
            for(int i=1;i<=x-1;++i){
                int p=2*i+1;
                int c=2*i+2;
                cout<<1<<" "<<p<< "\n";
                cout<<p<<" "<<c<<"\n";
            }
            for(int i=2*x+1;i<=n;++i){
                cout<<1<<" "<<i<<"\n";
            }
            if(n>=2)cout<<1<<" "<<2<<"\n";
        }else{
            cout<<"NO\n";
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin>>t;
    int temp=t;
    while(t--){
        solve(temp);
    }
    return 0;
}