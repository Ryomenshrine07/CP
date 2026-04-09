#include <vector>
#include <unordered_map>
#include <numeric>
#include <iostream>

using namespace std;

struct DSU {

	vector<int> parent, size;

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
	void unite(int i,int j){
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
			parent[jRep] = iRep;
			size[iRep] += size[jRep];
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
		vector<int>nums(n);
		for(int i=0;i<n;i++)cin>>nums[i];
		unordered_map<int,int> mpp;

		int index = 0;
		for(int &num: nums){
			if(!mpp.count(num)) mpp[num] = index++;
		}
		DSU dsu(index);
		for(auto &p: mpp){
			int num = p.first;
			int idx = p.second;
			if(mpp.count(num - 1)) dsu.unite(idx, mpp[num - 1]);
			if(mpp.count(num + 1)) dsu.unite(idx, mpp[num + 1]);  
		}
		int ans = 0;
		for(auto &p: mpp){
			int idx = p.second;
			ans = max(ans, dsu.sizeOfSet(idx));
		}
		cout<<ans<<endl;
	}
}