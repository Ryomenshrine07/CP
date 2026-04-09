#include <iostream>
#include <numeric>
#include <vector>
#include <unordered_set>

using namespace std;

struct DSU{

	vector<int> size,parent;
	DSU(int n){ init(n); };

	void init(int n){
		size.assign(n, 1);
		parent.resize(n);
		iota(parent.begin(), parent.end(), 0);
	}
	int find(int i){
		if(parent[i] != i){
			parent[i] = find(parent[i]);
		}
		return parent[i];
	}
	void unite(int i, int j){
		int iRep = find(i);
		int jRep = find(j);

		if(iRep == jRep) return;

		if(size[iRep] < size[jRep]){
			parent[iRep] = jRep;
			size[jRep] += size[iRep];
		}else if(size[jRep] < size[iRep]){
			parent[jRep] = iRep;
			size[iRep] += size[jRep];
		}else{
			parent[iRep] = jRep;
			size[jRep] += size[iRep];
		}
	}
	int sizeOfSet(int i){
		return size[find(i)];
	}
};


int main(){
	

	int t;cin>>t;
	while(t--){
		int n;cin>>n;
		vector<vector<int>> c(n,vector<int>(n));
		for(int i=0;i<n;i++){
			for(int j=0;j<n;j++) cin>>c[i][j];
		}
		DSU dsu(n);
		unordered_set<int> reps;
		for(int i=0;i<n;i++){
			for(int j=0;j<n;j++){
				if(c[i][j]){
					dsu.unite(i, j);
				}
			}
		}
		int ans = 0;
		for(int i=0;i<n;i++){
			reps.insert(dsu.find(i));
		}
		cout<<reps.size()<<endl;
	}
}