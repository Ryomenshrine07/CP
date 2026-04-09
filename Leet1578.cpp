#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*

    We are given an string containing lowercase character.. 
    => We want to make sure that there are not consecutive same characters in the string
    => To make sure that we are allowed to remove characters from that string
    => Now to remove a character from the string there exists an cost
    => And we are required to remove all consecutive characters from the string but with minimum cost at the
        end



*/

// Small Observations
/*

    1. Colors and needed time are two of same size
    2. Colors is string which contains only small case letters
    3. N is upto 10^5

*/

// Thoughts
/*

    So basically what i am seeing here is that we can simply use stack to comparem the consecutive charaters
    and during the removing process we can just pop or not inlcude the charaters (their indexes) of minmum 
    cost and add all the min cost of consecutive characters into a single variable

    ex:
        minCost += min(colors[i], colors[i-1]);
        maintain the indexes in the stack....


*/


int minCost(string &colors,vector<int> &c){
    stack<int> stk;
    stk.push(0);
    int minC = 0;
    for(int i=1;i<colors.size();i++){
        if(colors[stk.top()] == colors[i]){
            if(c[stk.top()] <= c[i]){
                minC += c[stk.top()];
                stk.pop();
                stk.push(i);
            }else{
                minC += c[i];
            }
            
        }else{
            stk.push(i);
        }
    }
    return minC;
}


void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;cin>>n;
        cin.ignore();
        vector<int> c(n);
        string colors;
        getline(cin, colors);
        for(int i=0;i<n;i++) cin>>c[i];
        int ans = minCost(colors, c);
        cout<<ans<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}