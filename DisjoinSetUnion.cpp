#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

class DisjoinSetUnion
{
public:
	vector<int> size,rank, parent;

	DisjoinSetUnion();

	DisjoinSetUnion(int n){
		rank.resize(n,0);
		size.resize(n,1);
		parent.resize(n);
		iota(parent.begin(), parent.end(), 0);
	}

	// return representative of the set
	int find(int i){

		// This optimization means that if the current
		// element is not directly connected to the
		// root node then find the root node of this 
		// set (representative of this disjoint set)
		// and assign it as the parent of i element 
		// directly. This makes sure that if find is 
		// called again for same element i then we 
		// don't have to traverse the parent array deeply
		// to find the root of it's set we simply return once....
		if(parent[i] != i){
			return parent[i] = find(parent[i]);
		}
		return parent[i];
	}

	// This will merge the two sets into one (basically union by rank)
	// void unite(int i, int j){

	// 	// find the representative of i element's set
	// 	int iRep = find(i);

	// 	// find the representative of j element's set
	// 	int jRep = find(j);

	// 	// If they already belong to same set then simply
	// 	// return....
	// 	if(iRep == jRep) return;

	// 	// [Optimization with rank]
	// 	// To merge these two sets we will compare their ranks
	// 	// in the tree. We will assing the parent or root of
	// 	// higher rank set'element to the lower rank set's element
	// 	// this way

	// 	if(rank[iRep] < rank[jRep]){
	// 		parent[iRep] = jRep;
	// 	}else if(rank[jRep] < rank[iRep]){
	// 		parent[jRep] = iRep;
	// 	}else{
	// 		parent[jRep] = iRep;
	// 		rank[iRep]++;
	// 	}
	// }
	// This will merge the two sets into one (basically union by size)
	void unite(int i, int j){

		// find the representative of i element's set
		int iRep = find(i);

		// find the representative of j element's set
		int jRep = find(j);

		// If they already belong to same set then simply
		// return....
		if(iRep == jRep) return;

		// [Optimization with size]
		// To merge these two sets we will compare their sizes
		// or no. of nodes in the tree. We will assing the parent 
		// or root of large size set'element to the small size 
		//	set's element 

		// first get the number of elements in the set or you can
		// say sizes the sets

		int iSize = size[iRep];
		int jSize = size[jRep];

		if(iSize < jSize){
			parent[iRep] = jRep;
			size[jRep] += size[iRep];
		}else{
			parent[jRep] = iRep;
			size[iRep] += size[jRep];
		}
	}
};

int main(){	

	DisjoinSetUnion dsu(6);
	dsu.unite(1,4);
	dsu.unite(2,3);
	dsu.unite(5,0);
	// bool isSameSet = (dsu.find(1) == dsu.find(2));
	// cout<<isSameSet<<endl;
	// for(int i=0;i<6;i++){
	// 	int rep = dsu.find(i);
	// 	cout<<i<<"<->"<<rep<<endl;
	// }

	for (int i = 0; i < 6; i++) {
        cout << "Element " << i << ": Representative = " 
             << dsu.find(i) << endl;
    }
}