#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'

// Problem Statement
/*
We are given two lists:
1. Shuffled sequence of strings.
2. Original (correct) sequence of strings.

We can perform one operation:
   - Cut a contiguous segment from the shuffled list
   - Reinsert it at any other position.

We need to find the minimum number of operations required
to transform the shuffled list into the original one.
*/

// Small Observations
/*
- Each operation can fix multiple out-of-place segments.
- Represent both lists as a permutation of indices relative to the original.
- The problem becomes: sort a permutation using the minimum number of
  cut-and-insert operations.
*/

// Thoughts
/*
1. Map each shuffled element to its index in the original.
2. Count "breakpoints" — positions where consecutive elements are not consecutive numbers.
3. Use IDA* (Iterative Deepening A*) search:
   - Each node = permutation state.
   - Each edge = one cut-and-insert operation.
   - Heuristic = (breakpoints + 2) / 3 (admissible bound).
4. Gradually increase search d limit until sorted permutation is found.
*/

int n;

int cb(const vector<int>& a) {
    int breaks = 0;
    int m = a.size();
    int prev = -1;
    for (int i = 0; i < m; ++i) {
        if (a[i] != prev + 1) ++breaks;
        prev = a[i];
    }
    if (prev != n - 1) ++breaks;
    return breaks;
}

bool explore(vector<int>& nums, int d, int l) {
    int br = cb(nums);
    if (br == 0) return true;
    int h = (br + 2) / 3;
    if (d + h > l) return false;

    int m = nums.size();
    for (int i = 0; i < m; ++i) {
        for (int j = i; j < m; ++j) {
            int len = j - i + 1;
            vector<int> temp;
            temp.reserve(m - len);
            for (int t = 0; t < i; ++t) temp.push_back(nums[t]);
            for (int t = j + 1; t < m; ++t) temp.push_back(nums[t]);

            for (int pos = 0; pos <= (int)temp.size(); ++pos) {
                if (pos == i) continue;
                vector<int> nxt;
                nxt.reserve(m);
                for (int t = 0; t < pos; ++t) nxt.push_back(temp[t]);
                for (int t = i; t <= j; ++t) nxt.push_back(nums[t]);
                for (int t = pos; t < (int)temp.size(); ++t) nxt.push_back(temp[t]);
                if (explore(nxt, d + 1, l)) return true;
            }
        }
    }
    return false;
}

void solve() {
    int N;
    if (!(cin >> N)) return;
    n = N;

    string tag;
    cin >> tag;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<string> shuffled(N), original(N);
    for (int i = 0; i < N; ++i) getline(cin, shuffled[i]);

    cin >> tag;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    for (int i = 0; i < N; ++i) getline(cin, original[i]);

    if (shuffled == original) {
        cout << 0 << endl;
        return;
    }

    unordered_map<string, int> pos;
    pos.reserve(N * 2);
    for (int i = 0; i < N; ++i) pos[original[i]] = i;

    vector<int> nums(N);
    for (int i = 0; i < N; ++i) nums[i] = pos[shuffled[i]];

    int br = cb(nums);
    int h0 = (br + 2) / 3;
    int l = h0;
    bool found = false;

    while (l <= N) {
        if (explore(nums, 0, l)) {
            cout << l << endl;
            found = true;
            break;
        }
        ++l;
    }

    if (!found) cout << N << endl;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
