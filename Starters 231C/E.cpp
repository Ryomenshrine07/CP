#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool check(int x, int n, const vector<int>& a) {
    if(n<=2){
        for(int val:a)if(val>=x)return true;
        return false;
    }
    int k=n/3+1;
    int lb, hb;
    if(n==3){
        lb=1;
        hb=3;
    }else{
        lb=2;
        hb=n-1;
    }
    int cnt = 0;
    int lIdx = -2;
    int qk = -1;
    for(int i=0;i<n;++i){
        if(a[i]>=x){
            int currPos=i+1;
            if(cnt==0){
                if(currPos<=lb){
                    cnt=1;
                    lIdx=currPos;
                    if(cnt==k)qk=lIdx;
                }
            }else{
                if(currPos>=lIdx+2){
                    cnt++;
                    lIdx=currPos;
                    if(cnt==k){
                        qk=lIdx;
                        break;
                    }
                }
            }
        }
    }
    return (cnt==k&&qk>=hb);
}

void solve() {
    int n;
    cin>>n;
    vector<int> a(n);
    int maxV=0;
    for(int i=0;i<n;++i){
        cin>>a[i];
        if(a[i]>maxV)maxV=a[i];
    }
    int left=1,right=maxV,ans=1;
    while(left<=right){
        int mid=left+(right-left)/2;
        if(check(mid,n,a)){
            ans=mid;
            left=mid+1;
        }else{
            right=mid-1;
        }
    }
    cout<<ans<<"\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin>>t;
    while(t--){
        solve();
    }
    return 0;
}