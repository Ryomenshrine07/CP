#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve() {
    int N,K;
    cin>>N>>K;
    vector<int> A(N);
    for(int i=0;i<N;i++){
        cin>>A[i];
    }
    sort(A.begin(), A.end(), greater<int>());
    long long maxP = 0;
    for(int i=0;i<N;i++){
        if(i<K){
            if(A[i]>5){
                maxP += (A[i] - 5);
            }
        }else{
            if(A[i]>10){
                maxP += (A[i] - 10);
            }
        }
    }
    cout<<maxP<<endl;
}
int main() {
    int t;
    cin>>t;
    while(t--){
        solve();
    }
    return 0;
}