#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;

struct DSU {
    vector<int> size, parent;
    DSU(int n){ init(n); }
    void init(int n){
        size.assign(n, 1);
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int i){
        if(parent[i] != i) parent[i] = find(parent[i]);
        return parent[i];
    }
    void unite(int i,int j){
        int a = find(i), b = find(j);
        if(a == b) return;
        if(size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
    }
    int sizeOfSet(int i){ return size[find(i)]; }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    int tc = 1;
    while(t--){
        string s; cin >> s;
        int q; cin >> q;
        vector<pair<int,int>> queries(q);
        for(int i=0; i<q; i++){
            cin >> queries[i].first >> queries[i].second;
        }

        // Mark which indices get deleted
        vector<bool> willDelete(s.size(), false);
        for(auto &qr : queries){
            if(qr.first == 2){
                willDelete[qr.second] = true;
            }
        }

        int n = s.size();
        DSU dsu(n);
        vector<bool> active(n, false);

        // Initially, all non-deleted indices are active
        for(int i = 0; i < n; i++){
            if(!willDelete[i]){
                active[i] = true;
            }
        }

        // Build DSU for current active segments
        for(int i = 1; i < n; i++){
            if(active[i] && active[i-1] && s[i] == s[i-1]){
                dsu.unite(i, i-1);
            }
        }

        // Process queries in reverse
        reverse(queries.begin(), queries.end());
        vector<int> ans;
        for(auto &qr : queries){
            int type = qr.first, i = qr.second;
            if(type == 1){
                ans.push_back(dsu.sizeOfSet(i));
            }else{
                active[i] = true;
                if (i > 0 && active[i-1] && s[i-1] == s[i]) dsu.unite(i, i-1);
                if (i + 1 < n && active[i+1] && s[i+1] == s[i]) dsu.unite(i, i+1);
            }
        }

        reverse(ans.begin(), ans.end());
        cout << "Case " << tc++ << ":\n";
        for (auto &x : ans) cout << x << "\n";
    }
    return 0;
}
