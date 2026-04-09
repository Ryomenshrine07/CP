#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int t;
    cin >> t;
    while(t--) {
        int n, m;
        cin >> n >> m;
        string s;
        cin >> s;

        int alice = count(s.begin(), s.end(), '1');
        int bob = m - alice;  
        int rem = n - m;
        int diff = bob + rem - alice;
        if(diff % 2 == 0){
            int x = diff / 2;
            if(x >= 0 && x <= rem){
                cout<<"Yes\n";
            }else{
                cout<<"No\n";
            }
        }else{
            cout<<"No\n";
        }
    }
    return 0;
}
