#include <iostream>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

long long solveMirrorSum(string s) {
    vector<int> freq(128, 0);
    for(char c:s){
        freq[c]++;
    }
    long long ans=0;
    for(char c='a';c<='m';++c){
        char m='a'+('z'-c);
        if(freq[c]>0||freq[m]>0){
            ans+=abs(freq[c]-freq[m]);
        }
    }
    for(char c='0';c<='4';++c){
        char m='0'+('9'-c);
        if(freq[c]>0||freq[m]>0){
            ans+=abs(freq[c]-freq[m]);
        }
    }
    return ans;
}

int main() {
    // Example 1
    string s1 = "ab1z9";
    cout << "Input: " << s1 << " -> Output: " << solveMirrorSum(s1) << endl;

    // Example 2
    string s2 = "4m7n";
    cout << "Input: " << s2 << " -> Output: " << solveMirrorSum(s2) << endl;

    // Example 3
    string s3 = "byby";
    cout << "Input: " << s3 << " -> Output: " << solveMirrorSum(s3) << endl;

    return 0;
}