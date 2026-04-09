#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXV = 1000005;
int mpf[MAXV], maxpf[MAXV], omega[MAXV];
bool is_prime_power[MAXV];

void precompute() {
    for (int i = 2; i < MAXV; ++i) {
        if (mpf[i] == 0) {
            for (int j = i; j < MAXV; j += i) {
                if (mpf[j] == 0) mpf[j] = i;
            }
        }
    }
    omega[1] = 0; maxpf[1] = 1; mpf[1] = 1; is_prime_power[1] = true;
    for (int i = 2; i < MAXV; ++i) {
        omega[i] = omega[i / mpf[i]] + 1;
        maxpf[i] = max(mpf[i], maxpf[i / mpf[i]]);
        if (i / mpf[i] == 1) is_prime_power[i] = true;
        else is_prime_power[i] = (mpf[i] == mpf[i / mpf[i]] && is_prime_power[i / mpf[i]]);
    }
}

void solve() {
    int n; cin >> n;
    vector<int> a(n);
    bool non_decreasing = true;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        if (i > 0 && a[i] < a[i - 1]) non_decreasing = false;
    }

    if (non_decreasing) {
        cout << "Bob\n"; return;
    }

    bool fixable = true;
    for (int i = 0; i < n; ++i) {
        if (!is_prime_power[a[i]]) { fixable = false; break; }
        if (i < n - 1 && maxpf[a[i]] > mpf[a[i + 1]]) { fixable = false; break; }
    }

    if (!fixable) {
        cout << "Alice\n";
    } else {
        long long total_moves = 0;
        for (int x : a) total_moves += max(0, omega[x] - 1);
        cout << (total_moves % 2 == 1 ? "Alice" : "Bob") << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    precompute();
    int t; cin >> t;
    while (t--) solve();
    return 0;
}