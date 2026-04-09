#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


void solve() {
    int n;
    cin>>n;
    vector<int> A(n);
    for (int i = 0; i < n; ++i) {
        cin >> A[i];
    }

    vector<int> ans(n);
    int hit = 0;

    for (int i = 0; i < n; ++i) {
        int hr = min(A[i], hit);
        ans[i] = hr;
        if (hr < A[i]) {
            hit++;
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << ans[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";
}

int main() {
    // Optimize I/O operations
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        solve();
    }
    return 0;
}