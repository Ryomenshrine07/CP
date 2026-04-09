#include <iostream>
#include <vector>
#include <unordered_map>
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

};


int main(){

	vector<vector<string>> accounts = {
	    {"John", "johnsmith@mail.com", "john_newyork@mail.com"},
	    {"John", "johnsmith@mail.com", "john00@mail.com"},
	    {"Mary", "mary@mail.com"},
	    {"John", "johnnybravo@mail.com"}
	};

	int n = accounts.size();
	// email -> name
	unordered_map<string, string> etn;
	for(int i=0;i<accounts.size();i++){
		for(int j=1;j<accounts[i].size();j++){
			if(!etn.count(accounts[i][j])){
				etn[accounts[i][j]] = accounts[i][0];
			}
		}
	}

	// email -> index
	unordered_map<string, int> eti;
	int idx = 0;
	for(int i=0;i<accounts.size();i++){
		for(int j=1;j<accounts[i].size();j++){
			if(!eti.count(accounts[i][j])){
				eti[accounts[i][j]] = idx++;
			}
		}
	}
	DSU dsu(idx);
	for(int i=0;i<accounts.size();i++){
		string firstEmail = accounts[i][1];
		int firstIdx = eti[firstEmail];
		// merge all emails of same account with first email
		// thus forming a set
		for(int j=2;j<accounts[i].size();j++){
			string currEmail = accounts[i][j];
			int currIdx = eti[currEmail];
			dsu.unite(firstIdx, currIdx);
		}
	}

	// Group emails accoding to dsu parent
	unordered_map<int ,vector<string>> mpp;
	for(auto &p: eti){
		string email = p.first;
		int index = p.second;

		int rep = dsu.find(index);
		mpp[rep].push_back(email);
	}

	// merge emails with name of account
	vector<vector<string>> ans;
	for(auto &p : mpp){
		vector<string> emails = p.second;
		sort(emails.begin(), emails.end());
		string name = etn[emails[0]];
		emails.insert(emails.begin(), name);
		ans.push_back(emails); 
	}

	for(int i=0;i<ans.size();i++){
		for(int j=0;j<ans[i].size();j++){
			cout<<ans[i][j]<<" ";
		}
		cout<<endl;
	}
	
}