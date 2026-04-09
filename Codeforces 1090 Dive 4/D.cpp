#include <iostream>
#include <vector>

using namespace std;
const int MAX_PRIME = 200000;
vector<int> prime;
bool isPrime[MAX_PRIME];
void sieve() {
    for(int i=0;i<MAX_PRIME;i++) isPrime[i] = true;
    isPrime[0]=isPrime[1]=false;
    for(int p=2;p*p<MAX_PRIME;p++){
        if(isPrime[p]){
            for(int i=p*p;i<MAX_PRIME;i+=p)
                isPrime[i]=false;
        }
    }
    for(int p=2;p<MAX_PRIME;p++) {
        if(isPrime[p]) prime.push_back(p);
    }
}

void solve() {
    int n;
    cin>>n;
    if(n==1){
        cout<<"1\n";
        return;
    }
    vector<long long> a(n);
    a[0]=prime[0];
    for(int i=1;i<n-1;++i){
        a[i]=(long long)prime[i-1]*prime[i];
    }
    a[n-1]=prime[n-2];
    for(int i=0;i<n;++i){
        cout<<a[i]<<(i==n-1?"":" ");
    }
    cout<<"\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    sieve();
    int t;
    cin>>t;
    while (t--){
        solve();
    }
    return 0;
}