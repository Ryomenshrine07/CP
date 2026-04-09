#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

long long power(long long base, long long exp) {
    long long res = 1;
    base %= 998244353;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % 998244353;
        base = (base * base) % 998244353;
        exp /= 2;
    }
    return res;
}

long long modInverse(long long n) {
    return power(n, 998244353 - 2);
}

void solve() {
    int N;
    cin >> N;
    map<int, int> counts;
    for (int i = 0; i < N; i++) {
        int a;
        cin >> a;
        counts[a]++;
    }

    vector<pair<int, int>> v(counts.rbegin(), counts.rend());
    long long ans = 0;
    int ss = 0; 

    for (auto const& [val, count] : v) {
        int C = count;
        int S = ss;
        long long oddP = 0;
        long long currP = 1; 

        for (int j = 1; j <= C; j++) {
            currP = (currP * (C - j + 1)) % 998244353;
            currP = (currP * modInverse(C + S - j + 1)) % 998244353;
            
            if (j % 2 == 1) {
                oddP = (oddP + currP) % 998244353;
            } else {
                oddP = (oddP - currP + 998244353) % 998244353;
            }
        }
        
        long long con = (1LL * val * oddP) % 998244353;
        ans = (ans + con) % 998244353;
        
        ss += C;
    }

    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}