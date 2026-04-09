#include <iostream>

void solve() {
    int n;
    std::cin >> n;

    // Step 1: Find k, the length of the secret range [l, r]
    long long sum_p_total = (long long)n * (n + 1) / 2;
    std::cout << "2 1 " << n << std::endl;
    long long sum_a_total;
    std::cin >> sum_a_total;
    
    long long k = sum_a_total - sum_p_total;

    // Step 2: Binary search for r
    long long low = 1, high = n;
    long long r = n; // Initialize with a valid fallback

    while (low <= high) {
        long long mid = low + (high - low) / 2;
        if (mid < 1) { // Safety check, though low starts at 1
            low = mid + 1;
            continue;
        }
        
        // Query for sums of prefixes to calculate diff(1, mid)
        std::cout << "1 1 " << mid << std::endl;
        long long sp_prefix;
        std::cin >> sp_prefix;

        std::cout << "2 1 " << mid << std::endl;
        long long sa_prefix;
        std::cin >> sa_prefix;
        
        long long diff = sa_prefix - sp_prefix;
        
        if (diff == k) {
            // All modified elements are in [1, mid], so r could be mid or smaller
            r = mid;
            high = mid - 1;
        } else {
            // Not all modified elements are in [1, mid], so r must be larger than mid
            low = mid + 1;
        }
    }
    
    // Step 3: Calculate l and print the answer
    long long l = r - k + 1;
    std::cout << "! " << l << " " << r << std::endl;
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