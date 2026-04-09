#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;
const ll INF = 1e16;

struct Node {
    ll s0e0, s0e1, s1e0, s1e1;
    Node() : s0e0(-INF), s0e1(-INF), s1e0(-INF), s1e1(-INF) {}
};

Node merge(const Node& L, const Node& R) {
    Node res;
    res.s0e0 = max({L.s0e0, R.s0e0, L.s0e0 + R.s0e0, L.s0e1 + R.s1e0});
    res.s0e1 = max({L.s0e1, R.s0e1, L.s0e0 + R.s0e1, L.s0e1 + R.s1e1});
    res.s1e0 = max({L.s1e0, R.s1e0, L.s1e1 + R.s1e0, L.s1e0 + R.s0e0});
    res.s1e1 = max({L.s1e1, R.s1e1, L.s1e1 + R.s1e1, L.s1e0 + R.s0e1});
    return res;
}

Node tree[800005];
ll prime[200005];

void build(int node, int start, int end) {
    if (start == end) {
        tree[node].s0e1 = prime[start]; 
        tree[node].s1e0 = -prime[start]; 
        return;
    }
    int mid = (start + end) / 2;
    build(2 * node, start, mid);
    build(2 * node + 1, mid + 1, end);
    tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
}

Node query(int node, int start, int end, int L, int R) {
    if (R < start || end < L) return Node();
    if (L <= start && end <= R) return tree[node];
    int mid = (start + end) / 2;
    return merge(query(2 * node, start, mid, L, R), 
                 query(2 * node + 1, mid + 1, end, L, R));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    cin >> N >> Q;
    for (int i = 1; i <= N; i++) {
        ll x; cin >> x;
        prime[i] = -x; 
    }
    build(1, 1, N);
    while (Q--) {
        int L, R;
        cin >> L >> R;
        Node res = query(1, 1, N, L, R);
        ll ans = max({0LL, res.s0e0, res.s0e1});
        cout << ans << "\n";
    }

    return 0;
}