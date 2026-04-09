#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*





*/

// Small Observations
/*





*/

// Thoughts
/*






*/


vector<int> getPrimes(int limit = 1000) {
    vector<bool> sieve(limit + 1, true);
    sieve[0] = sieve[1] = false;
    for (int i = 2; i * i <= limit; i++) {
        if (sieve[i]) {
            for (int j = i * i; j <= limit; j += i) {
                sieve[j] = false;
            }
        }
    }
    vector<int> primes;
    for (int i = 2; i <= limit; i++) {
        if (sieve[i]) primes.push_back(i);
    }
    return primes;
}

long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}


void solve() {
    int t;
    cin >> t;
    vector<int> primes = getPrimes();
    while (t--) {
        int n;cin>>n;
        vector<long long>a(n);
        for(int i=0;i<n;i++) cin>>a[i];

        int g = 0;
        for(auto &num: a){
            g = gcd(g, num);
        }
        if(g == 1){
            cout<<2<<endl;
            continue;
        }

        int ans = -1;
        for(int p : primes){
            if(g % p != 0){
                ans = p;
                break;
            }
        }
        cout<<ans<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}