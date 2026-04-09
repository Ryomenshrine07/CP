#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

const ll INF = 1e18;

struct Fenwick {
    int n;
    vector<ll> count, sum;
    Fenwick(int n) : n(n), count(n + 1, 0), sum(n + 1, 0) {}

    void update(int i, int c, ll s) {
        for (; i <= n; i += i & -i) {
            count[i] += (ll)c;
            sum[i] += s;
        }
    }

    ll query_top_k(int k, const vector<int>& coords) {
        if (k <= 0) return 0;
        if (count[n] < k) return -INF;

        int pos = 0;
        ll current_count = 0;
        ll current_sum = 0;
        int target = (int)count[n] - k; 

        for (int i = 1 << 18; i > 0; i >>= 1) {
            if (pos + i <= n && current_count + count[pos + i] <= (ll)target) {
                pos += i;
                current_count += count[pos];
                current_sum += sum[pos];
            }
        }

        ll top_sum = sum[n] - current_sum;
        ll top_cnt = count[n] - current_count;

        if (top_cnt > k) {
            top_sum -= (ll)(top_cnt - k) * (pos < coords.size() ? coords[pos] : 0);
        }
        return top_sum;
    }
};

void solve() {
    int n, m;
    if (!(cin >> n >> m)) return;

    vector<pair<int, int>> a(n), shop(m);
    vector<int> coords;
    for (int i = 0; i < n; i++) {
        cin >> a[i].first >> a[i].second;
        coords.push_back(a[i].first);
    }
    for (int i = 0; i < m; i++) cin >> shop[i].first >> shop[i].second;

    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());

    auto get_coord = [&](int x) {
        return lower_bound(coords.begin(), coords.end(), x) - coords.begin() + 1;
    };

    vector<vector<int>> by_y(n + 1);
    for (int i = 0; i < n; i++) by_y[a[i].second].push_back(a[i].first);

    Fenwick ft(coords.size());
    ll v_base = 0;
    vector<ll> g(n + 2, -INF);

    // Iterating backwards ensures that when we are at size k, 
    // all particles with reactivity >= k-1 are in the Fenwick tree.
    for (int k = n + 1; k >= 1; k--) {
        if (k - 1 <= n) {
            for (int x : by_y[k - 1]) ft.update(get_coord(x), 1, (ll)x);
        }

        if (k <= n) {
            v_base = max(v_base, ft.query_top_k(k, coords));
        }
        // g[k] is the max energy from (k-1) particles that can support a subset of size k
        g[k] = ft.query_top_k(k - 1, coords);
    }

    // This prefix max is the key. It says: "For a shop particle that allows 
    // up to size S, what is the best (k-1) subset we can pick for ANY 1 <= k <= S?"
    vector<ll> pref_g(n + 2, -INF);
    for (int k = 1; k <= n + 1; k++) {
        pref_g[k] = max(pref_g[k - 1], g[k]);
    }

    for (int i = 0; i < m; i++) {
        int xs = shop[i].first;
        int ys = min(shop[i].second, n);
        
        ll best_with_shop = (ll)xs + pref_g[ys + 1];
        cout << max(v_base, best_with_shop) << (i == m - 1 ? "" : " ");
    }
    cout << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int t; cin >> t;
    while (t--) solve();
    return 0;
}