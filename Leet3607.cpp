#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*

    Given an graph, where each node is a station (all online inititally)
    there are c stations in total.

    There is an array of queries where there exists two types of queries
    1. [1, x] -> if x station is online then return station x. but if x station is offline then return 
        the lowest or smallest id station. And if there are no such station then return -1; 

    2 [2, x] -> Put station x as offline


*/

// Small Observations
/*

    Since this is a query problem which requires the stations to be marked as online and offline,
    and the connected nodes (directly or indirectly) will serve for each other (thus belonging to a
    same set), We can use DSU here...

    We can make set of the neighbour nodes for node as their parent each node and simply get the smallest
    station connected to them as set mentains the order of increasing.. 


*/

// Thoughts
/*






*/


struct DSU {
    vector<int> parent, size;

    DSU(int n) {
        parent.resize(n + 1);
        size.assign(n + 1, 1);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int v) {
        if (v == parent[v]) return v;
        return parent[v] = find(parent[v]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};


void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n,c,q;cin>>n>>c>>q;
        vector<vector<int>>con(n,vector<int>(2));
        for(int i=0;i<n;i++){
            cin>>con[i][0];
            cin>>con[i][1];
        }
        vector<vector<int>>que(q, vector<int>(2));
        for(int i=0;i<q;i++){
            cin>>que[i][0];
            cin>>que[i][1];
        }
        DSU dsu(c);
        vector<bool> isOnline(c+1, true);
        vector<set<int>> s(c+1);
        for(int i=0;i<n;i++){
            dsu.unite(con[i][0], con[i][1]);
        }
        for(int i=1;i<=c;i++){
            int root = dsu.find(i);
            s[root].insert(i);
        }
        vector<int> ans;
        for(auto &query : que){
            int type = query[0];
            int x = query[1];
            int root = dsu.find(x);

            if(type == 1){
                if(isOnline[x]) ans.push_back(x);
                else if(!s[root].empty()) ans.push_back(*s[root].begin());
                else ans.push_back(-1);
            }else{
                if(isOnline[x]){
                    isOnline[x] =false;
                    s[root].erase(x);
                }
            }
        }
        for(auto &a: ans){
            cout<< a<< " ";
        }
        cout<<endl;

    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}