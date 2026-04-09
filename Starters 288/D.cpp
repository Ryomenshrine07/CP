#include <iostream>

using namespace std;

long long v = 1e9 + 7;

long long p(long long b, long long e) {
    long long r = 1;
    b %= v;
    while (e > 0) {
        if (e % 2 == 1) r = (r * b) % v;
        b = (b * b) % v;
        e /= 2;
    }
    return r;
}

long long i(long long n) {
    return p(n, v - 2);
}

void s() {
    long long n, m;
    cin>>n>>m;

    if (n == 1) {
        cout << 0 << "\n";
        return;
    }
    long long x = (m % v * ((m + 1) % v)) % v;
    x = (x * i(2)) % v;
    long long y = (n % v * p(m, n - 1)) % v;
    y = (y * x) % v;
    long long z = 0;
    for (int k = 1; k <= m; ++k) {
        z = (z + p(k, n)) % v;
    }
    cout << (y - z + v) % v << "\n";
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        s();
    }
    return 0;
}