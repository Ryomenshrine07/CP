#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

void solve() {
    int N,K;
    cin>>N>>K;
    vector<int> B(N);
    vector<int> S,U;
    for(int i=0;i<N;++i){
        cin>>B[i];
        if(B[i]==1){
            S.push_back(i + 1); 
        }else{
            U.push_back(i + 1);
        }
    }
    for(int i=0;i<S.size();++i){
        for(int j=i+1;j<S.size();++j){
            if(abs(S[i]-S[j])<=K){
                cout << "No" << endl;
                return;
            }
        }
    }
    for(int u:U){
        bool block=false;
        for(int s:S){
            if(abs(u-s)<=K){
                block=true;
                break;
            }
        }
        if(!block){
            cout<<"No"<<endl;
            return;
        }
    }
    cout<<"Yes"<<endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int T;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}