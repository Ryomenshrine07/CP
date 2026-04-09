#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;


string addA(string s, int a){
    for(int i=1;i<s.size();i+=2){
        s[i] = ((s[i] - '0' + a) % 10) + '0';
    }
    return s;
}

string rotateB(string s, int b){
    int n = s.size();
    return s.substr(n - b) + s.substr(0, n - b);
}


void dfs(string s, int a, int b, unordered_set<string> &visited, string &ans){
	if(visited.count(s)) return;
    visited.insert(s);
    ans = min(ans, s);

    // apply operation 1 (add a to odd indices)
    dfs(addA(s, a), a, b, visited, ans);

    // apply operation 2 (rotate right by b)
    dfs(rotateB(s, b), a, b, visited, ans);
}

int main(){

	int t;cin>>t;
	while(t--){
		int a,b;cin>>a>>b;
		string s;cin>>s;
		unordered_set<string> visited;
        string ans = s;
        dfs(s, a, b, visited, ans);
        cout<<"ANS :"<<ans<<endl;
	}
	return 0;
}