#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*

    Given two strings check that they are anagrams 
    => We need to check if the characters in the given strings have same frequency


*/

// Small Observations
/*



*/

// Thoughts
/*


    We can maintain the frequency array for booth the name



*/



void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;cin>>n;
        cin.ignore();
        string s1,s2;
        cin>> s1 >>s2;

        vector<int> freqA(26);
        vector<int> freqB(26);
        for(char c: s1){
            freqA[c-'a']++;
        }
        for(char c: s2){
            freqB[c-'a']++;
        }

        bool match = true;
        for(int i=0;i<26;i++){
            if(freqA[i] != freqB[i]){
                match = false;
                break;
            }
        }
        if(match){
            cout<<"YES"<<endl;
        }else{
            cout<<"NO"<<endl;
        }
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}