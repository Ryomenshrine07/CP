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
			parent[iRep] = jRep;
			size[jRep] += size[iRep];
		}
	}
	int sizeOfSet(int i){
		return size[find(i)];
	}

};



int main(){
	int n,m,q;
	cin>>n>>m>>q;
	vector<vector<int>> fruits(m, vector<int>(3,0));
	for(int i=0;i<m;i++){
		cin>>fruits[i][0];
		cin>>fruits[i][1];
		cin>>fruits[i][2];
	}
	vector<vector<int>> queries(q, vector<int>(3,0));
	for(int i=0;i<q;i++){
		queries[i][0] = i;
		cin>>queries[i][1];
		cin>>queries[i][2];
	}
	sort(fruits.begin(), fruits.end(), [](const vector<int>&a, const vector<int>&b){
		return a[2] > b[2];
	});

	sort(queries.begin(), queries.end(), [](const vector<int>&a, const vector<int>&b) {
		return a[2] > b[2];
	});

	DSU dsu(n);
	vector<int>ans(q);
	int idx = 0;
	for(auto & qr : queries){
		int index = qr[0];
		int node = qr[1];
		int weight = qr[2];

		while(idx < m && fruits[idx][2] >= weight){
			dsu.unite(fruits[idx][0], fruits[idx][1]);
			idx++;
		}
		ans[index] = dsu.sizeOfSet(node);
	}

	for(int i=0;i<q;i++){
		cout<<ans[i]<<endl;
	}
}





