#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;
int getF(const vector<int>& a){
    int n=a.size();
    int p=0,cnt=0;
    while(p<n){
        cnt++;
        p += a[p];
    }
    return cnt;
}

void solve() {
    int n;
    cin>>n;
    vector<int> a(n);
    int n1=0,n2=0;
    vector<int> I1;
    for(int i=0;i<n;++i){
        cin>>a[i];
        if(a[i]==1){
            n1++;
            I1.push_back(i + 1);
        }else{
            n2++;
        }
    }
    int maxF=n1+(n2+1)/2;
    if(getF(a)==maxF){
        cout<<0<<"\n";
        return;
    }
    if(n1==0){
        cout<<0<<"\n";
        return;
    }
    vector<int> b(n1);
    for(int i=0;i<n1;++i){
        b[i]=I1[i]-(i+1);
    }
    priority_queue<int> pq;
    for(int x:b){
        pq.push(x);
        pq.push(x);
        pq.pop();
    }
    vector<int> z(n1);
    for(int i=n1-1;i>=0;--i){
        z[i]=pq.top();
        pq.pop();
    }
    long long minS=0;
    int maxA=(n2/2)*2;
    for(int i=0;i<n1;){
        int j=i;
        while(j<n1&&z[j]==z[i])j++;

        int V=z[i];
        int E;
        if(V%2==0){
            E=V;
        }else{
            int c_less=0,c_more=0;
            for(int k=i;k<j;++k){
                if(b[k]<V)c_less++;
                else if(b[k]>V)c_more++;
            }
            E=(c_less>=c_more)?V-1:V+1;
        }
        if(E<0)E=0;
        if(E>maxA)E=maxA;
        for(int k=i;k<j;++k){
            minS+=abs(b[k]-E);
        }
        i=j;
    }
    cout<<minS<<"\n";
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