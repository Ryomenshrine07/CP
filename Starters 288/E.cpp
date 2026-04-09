#include <iostream>

using namespace std;

void s() {
    long long n, q;
    cin>>n>>q;
    long long k = (n + q) / (q + 1);
    cout << k / 2 << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        s();
    }
    return 0;
}