#include <iostream>
#include <vector>
#include <string>

using namespace std;
struct Op{
    int L, R;
};
void solve() {
    int N;
    cin>>N;
    string s1,s2;
    cin>>s1>>s2;
    vector<int> A(N), B(N), D(N);
    for(int i=0;i<N;++i){
        A[i]=s1[i]-'0';
        B[i]=s2[i]-'0'; 
        D[i]=A[i]^B[i];
    }
    vector<int> X(N+2,0);
    X[1]=D[0];
    for(int i=2;i<=N;++i){
        X[i]=D[i-1]^D[i-2];
    }
    X[N+1]=D[N-1];
    vector<int> p;
    for(int i=1;i<=N+1;++i){
        if(X[i]==1) p.push_back(i);
    }
    vector<Op> ops;
    int tc = 0;
    auto perform=[&](int L,int R){
        if(L>R) return;
        if(A[L-1]==A[R-1]) tc++;
        for(int i=L-1;i<=R-1;++i){
            A[i]=1-A[i];
        }
        ops.push_back({L, R});
    };
    for(int i=0;i<(int)p.size();i+=2){
        int u=p[i];
        int v = p[i + 1];
        if(v==N+1){
            perform(u, N);
        }else{
            int costA=(A[u-1]==A[v-2]?1:0);
            int costB=(A[v-1]==A[N-1]?1:0);
            int temp_AN=1-A[N-1];
            costB+=(A[u-1]==temp_AN?1:0);
            if(costA<=costB){
                perform(u, v - 1);
            }else{
                perform(v, N);
                perform(u, N);
            }
        }
    }
    cout<<tc<<"\n";
    cout<<ops.size()<<"\n";
    for(const auto& op:ops){
        cout<<op.L<<" "<<op.R<<"\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        solve();
    }
    return 0;
}