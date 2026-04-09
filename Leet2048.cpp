#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>

using namespace std;

bool isBeautiful(int x){
    vector<int> freq(10, 0);
    int temp = x;
    while(temp > 0){
        freq[temp % 10]++;
        temp /= 10;
    }
    for(int d = 1; d <= 9; d++){
        if(freq[d] != 0 && freq[d] != d) return false;
    }
    return true;
}

vector<int> generateBalancedNumbers(){
    vector<int> res;
    for(int i = 1; i <= 10000000; i++){
        if (isBeautiful(i)) res.push_back(i);
    }
    sort(res.begin(), res.end());
    return res;
}

int nextBeautifulNumber(int n){

    vector<int> c = generateBalancedNumbers();
    auto it = upper_bound(c.begin(), c.end(), n);
    return *it;
}

int main(){

	int t;cin>>t;
	while(t--){
		int n;cin>>n;
		int ans = nextBeautifulNumber(n);
		cout<<ans<<endl;
	}
}