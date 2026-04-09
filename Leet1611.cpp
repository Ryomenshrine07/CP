#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*

    Given a number n we need to turn it into 0 witn given two operations =>
    => 1. Turn the rightmost bit to 0;
    => 2. If any cosecutive bit is diff ex => 1 0 [i, i-1] then set the leftmost 1 bit to zero


*/

// Small Observations
/*

    1. Given cosntraints are 10^9 so we can do recursion with the use of mask bit and gray range

*/

// Thoughts
/*






*/

int minimumOneBitOperations(int n) {
    if(n == 0) return 0;

    // Step 2: Find most significant bit (MSB)
    int msb = 31 - __builtin_clz(n);

    // Step 3: Compute mask and Gray range
    int mask = 1 << msb;                 // mask = 2^msb
    int range = (1 << (msb + 1)) - 1;    // range = (2^(msb+1)) - 1

    // Step 4: Flip the MSB
    int next = n ^ mask;                 // remove MSB from n

    // Step 5: Recurse for the remaining part
    int resNext = minimumOneBitOperations(next);

    // Step 6: Apply Gray code inversion formula
    return range - resNext;

    // Step 7: Return result (handled by recursion)
}


void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;cin>>n;
        bitset<32> bit(n);
        
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}