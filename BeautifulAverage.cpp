#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int main() {
    int t;
    cin >> t;
    while(t--) {
        int n;cin>>n;
        vector<int> a(n);
        for(int i=0;i<n;i++)cin>>a[i];
        int maxV = 0;
        for(int i=0;i<n;i++){
            int currSum = a[i];
            int j = i + 1;
            for(j=i+1;j<n;j++){
                currSum += a[j];
            }
            int avg = currSum / (j - i);
            avg = max(avg, a[i]);
            maxV = max(maxV, avg);
        }
        cout<<maxV<<endl;
    }
    return 0;
}
