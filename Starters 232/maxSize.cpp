#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
struct Node {
    int cnt;
    long long sum;
};

Node tree[800005];
int n, q;

void update(int node, int L, int R, int val){
    if(L==R){
        tree[node].cnt++;
        tree[node].sum+=val;
        return;
    }
    int mid=(L+R)/2;
    if(val<=mid) update(2*node,L,mid,val);
    else update(2*node+1,mid+1,R,val);
    tree[node].cnt =tree[2*node].cnt+tree[2*node+1].cnt;
    tree[node].sum =tree[2*node].sum+tree[2*node+1].sum;
}

int qT(int node, int L, int R, long long Y){
    if(Y<=0) return 0;
    if(L==R){
        return min((long long)tree[node].cnt, Y / L);
    }
    int mid=(L+R)/2;
    if(tree[2*node].sum<=Y){
        return tree[2*node].cnt+qT(2*node+1,mid+1,R,Y-tree[2*node].sum);
    }else{
        return qT(2*node,L,mid,Y);
    }
}

struct Query{
    int id, x;
    long long y;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin>>n>>q;
    vector<int> a(n+1);
    for(int i=1;i<=n;i++)cin>>a[i];

    vector<Query> qrs(q);
    vector<vector<int>> qX(n+1);
    for(int i=0;i<q;i++){
        qrs[i].id = i;
        cin>>qrs[i].x>>qrs[i].y;
        qX[qrs[i].x].push_back(i);
    }
    vector<int> ans(q);
    for(int i=1;i<=n;i++){
        update(1,1,n,a[i]);
        for(int q_idx:qX[i]){
            ans[q_idx]=qT(1,1,n,qrs[q_idx].y);
        }
    }
    for(int i=0;i<q;i++){
        cout << ans[i] << "\n";
    }
    return 0;
}