#include <iostream>
#include <vector>
#include <string>

using namespace std;

long long power(long long base, long long exp) {
    long long res = 1;
    base %= 1000000007;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % 1000000007;
        base = (base * base) % 1000000007;
        exp /= 2;
    }
    return res;
}

long long modInverse(long long n) {
    return power(n, 1000000007 - 2);
}

void solve() {
    int n;
    long long x;
    cin >> n >> x;

    vector<long long> multipliers;
    long long b_sum = 0;
    long long mod = 1000000007;

    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        char op = s[0];
        long long y = stoll(s.substr(1));
        if (op == '+') {
            b_sum = (b_sum + y) % mod;
        } else if (op == '-') {
            b_sum = (b_sum - y + mod) % mod;
        } else if (op == 'x') {
            multipliers.push_back(y % mod);
        } else if (op == '/') {
            multipliers.push_back(modInverse(y));
        }
    }

    int m = multipliers.size();
    // dp[i][j] = sum of products of all subsets of size j using first i multipliers
    vector<long long> dp(m + 1, 0);
    dp[0] = 1;
    for (long long val : multipliers) {
        for (int j = m; j >= 1; --j) {
            dp[j] = (dp[j] + dp[j - 1] * val) % mod;
        }
    }

    // Total product of all a_i (including those that are 1)
    long long total_a_prod = 1;
    for (long long val : multipliers) total_a_prod = (total_a_prod * val) % mod;

    long long expected_b_contribution = 0;
    vector<long long> inv(n + 1);
    for(int i=1; i<=n; ++i) inv[i] = modInverse(i);

    // Combination logic: If an additive op is at pos k, it's followed by n-k elements.
    // The expected product of those n-k elements:
    // We pick n-k elements from the other n-1 elements.
    // Only 'm' of those elements are not 1.
    for (int k = 1; k <= n; ++k) {
        // Ways to choose n-k elements from n-1
        // Expected product = Sum of all possible products / C(n-1, n-k)
        // A subset of size n-k is formed by picking 'j' elements from 'm' multipliers
        // and (n-k-j) elements from the (n-1-m) additive ops (which are all '1').
        
        long long sum_products_at_dist_d = 0;
        int d = n - k; // number of elements after the current one
        
        // Use the property: Expected product of d elements from set S 
        // is (Sum of products of size j from M) * C(n-1-m, d-j) / C(n-1, d)
        // But since additive ops have a=1, it's simpler:
        // The expected value of a single multiplier is avg(M) = (sum M + (n-1-m)*1)/(n-1) ? No.
        
        // Simpler: The expected product of d random elements is 
        // (Sum of products of size d) / C(n, d)
    }

    // Refined approach: Due to linearity of expectation, E[final] = x*E[prod a] + sum E[b_i * prod a_after]
    // E[prod a_after | pos of b_i is k] = E[product of n-k elements from S \ {i}]
    // Let P_d be the expected product of d elements chosen from S \ {i}.
    // Since for all b_i, a_i = 1, S \ {i} is the same set of 'a' values.
    
    vector<long long> P(n, 0);
    long long fact_n_inv = modInverse(n);
    // Combination C(n-1, d)
    vector<long long> comb(n, 0);
    
    // DP state dp[j] already contains sum of products of size j from the 'm' multipliers.
    // All other n-m elements have a=1.
    // To get sum of products of size d from all n-1 elements:
    // TotalSum(d) = sum_{j=0}^d (dp[j] * C(n-1-m, d-j))
    
    vector<vector<long long>> C(n + 1, vector<long long>(n + 1, 0));
    for (int i = 0; i <= n; i++) {
        C[i][0] = 1;
        for (int j = 1; j <= i; j++) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % mod;
    }

    for (int d = 0; d < n; d++) {
        long long total_sum_d = 0;
        for (int j = 0; j <= min(d, m); j++) {
            if (d - j <= n - 1 - m) {
                total_sum_d = (total_sum_d + dp[j] * C[n - 1 - m][d - j]) % mod;
            }
        }
        P[d] = (total_sum_d * modInverse(C[n - 1][d])) % mod;
    }

    long long avg_P = 0;
    for (int d = 0; d < n; d++) avg_P = (avg_P + P[d]) % mod;
    avg_P = (avg_P * modInverse(n)) % mod;

    long long ans = (x % mod * total_a_prod) % mod;
    ans = (ans + b_sum * avg_P) % mod;

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}