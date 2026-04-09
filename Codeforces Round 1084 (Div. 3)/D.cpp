#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Find the starting index of the lexicographically smallest cyclic shift
int get_minimal_rotation(const vector<int>& v) {
    int n = v.size();
    int i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        int a = v[(i + k) % n];
        int b = v[(j + k) % n];
        if (a == b) {
            k++;
        } else {
            if (a > b) i += k + 1;
            else j += k + 1;
            if (i == j) j++;
            k = 0;
        }
    }
    return min(i, j);
}

void solve() {
    int n, x, y;
    cin >> n >> x >> y;
    vector<int> p(n);
    for (int i = 0; i < n; ++i) cin >> p[i];

    vector<int> M, S;
    for (int i = 0; i < x; ++i) S.push_back(p[i]);
    for (int i = x; i < y; ++i) M.push_back(p[i]);
    for (int i = y; i < n; ++i) S.push_back(p[i]);

    // Handle M (the segment between portals)
    int start_m = get_minimal_rotation(M);
    vector<int> M_star;
    for (int i = 0; i < M.size(); ++i) {
        M_star.push_back(M[(start_m + i) % M.size()]);
    }

    // Find first element in M_star different from M_star[0]
    int m_diff = M_star[0];
    for (int val : M_star) {
        if (val != M_star[0]) {
            m_diff = val;
            break;
        }
    }

    bool placed = false;
    vector<int> ans;
    for (int s_i : S) {
        if (!placed) {
            bool should_put = false;
            if (M_star[0] < s_i) should_put = true;
            else if (M_star[0] > s_i) should_put = false;
            else {
                // If the first elements match, compare with the first differing element
                if (m_diff < M_star[0]) should_put = true;
                else should_put = false;
            }
            if (should_put) {
                for (int v : M_star) ans.push_back(v);
                placed = true;
            }
        }
        ans.push_back(s_i);
    }

    if (!placed) {
        for (int v : M_star) ans.push_back(v);
    }

    for (int i = 0; i < n; ++i) {
        cout << ans[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

