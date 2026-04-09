#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canSurvive(int mid, int m, const vector<int>& a){
    if(mid == 0) return true;
    long long total = 0;
    for(int units:a){
        total+=(units/mid);
    }
    return total>=m;
}

void solve() {
    int n, m;
    cin>>n>>m;
    vector<int> a(n);
    int maxi = 0;
    for(int i=0;i<n;++i){
        cin >> a[i];
        maxi = max(maxi, a[i]);
    }
    int low=1,high=maxi;
    int ans=0;
    while(low<=high){
        int mid=low+(high-low)/2;
        if(canSurvive(mid,m,a)){
            ans=mid;   
            low=mid+1;
        } else {
            high=mid-1;
        }
    }
    cout<<ans<<endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    solve();
    return 0;
}