#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

#ifdef _WIN32
#include <intrin.h>
#endif

void solve() {
    int a, b;
    std::cin >> a >> b;

    if (a == b) {
        std::cout << 0 << "\n\n";
        return;
    }

    if (a < b) {
        int msa = 0;
        if (a > 0) {
#if defined(__GNUC__) || defined(__clang__)
            msa = 31 - __builtin_clz(a);
#elif defined(_WIN32)
            unsigned long index;
            _BitScanReverse(&index, a);
            msa = index;
#endif
        }

        int msb = 0;
        if (b > 0) {
#if defined(__GNUC__) || defined(__clang__)
            msb = 31 - __builtin_clz(b);
#elif defined(_WIN32)
            unsigned long index;
            _BitScanReverse(&index, b);
            msb = index;
#endif
        }

        if (msa < msb) {
            std::cout << -1 << "\n";
        } else {
            std::cout << 1 << "\n";
            std::cout << (a ^ b) << "\n";
        }
    } else { // a > b
        if ((a ^ b) > a) {
            std::cout << 2 << "\n";
            std::cout << b << " " << a << "\n";
        } else {
            std::cout << 1 << "\n";
            std::cout << (a ^ b) << "\n";
        }
    }
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    int t;
    std::cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
