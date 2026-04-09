#include <iostream>

using namespace std;

void solve() {
    long long n;
    cin>>n;

    long long k = n / 2;
    long long ans = k * (k + 1);
    cout << ans << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}