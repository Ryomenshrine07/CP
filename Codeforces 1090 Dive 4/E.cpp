#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAX_NODES = 10000005;
int trie[MAX_NODES][2];
int trie_cnt = 1;
void reset_trie(){
    trie_cnt = 1;
    trie[0][0] = trie[0][1] = 0;
}
void trie_insert(int x){
    int curr=0;
    for(int i=29;i>=0;i--){
        int bit=(x>>i)&1;
        if(!trie[curr][bit]){
            trie[trie_cnt][0]=trie[trie_cnt][1] = 0;
            trie[curr][bit]=trie_cnt++;
        }
        curr=trie[curr][bit];
    }
}
int trie_query(int x){
    int curr=0;
    int res=0;
    for(int i=29;i>=0;i--){
        int bit=(x>>i)&1;
        if(trie[curr][!bit]){
            res|=(1<<i);
            curr=trie[curr][!bit];
        }else if(trie[curr][bit]){
            curr=trie[curr][bit];
        }else{
            return 0; 
        }
    }
    return res;
}

void solve() {
    int n;
    cin>>n;
    vector<int> a(n);
    for(int i=0;i<n;i++)cin>>a[i];
    reset_trie();
    int max_xor=0;
    for(int i=0;i<n;i++){
        if(i>0){
            max_xor=max(max_xor,trie_query(a[i]));
        }
        trie_insert(a[i]);
    }
    cout<<max_xor<<"\n";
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