#include <bits/stdc++.h>
using namespace std;

bool isNonDecreasing(const string &s, const vector<int> &indices) {
    for (int i = 1; i < (int)indices.size(); i++) {
        if (s[indices[i]] < s[indices[i - 1]]) return false;
    }
    return true;
}

bool isPalindrome(const string &s, const vector<int> &indices) {
    unordered_set<int> remove(indices.begin(), indices.end());
    string x = "";
    for (int i = 0; i < (int)s.size(); i++) {
        if (remove.find(i) == remove.end()) x += s[i];
    }
    int l = 0, r = x.size() - 1;
    while (l < r) {
        if (x[l++] != x[r--]) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;
        bool found = false;

        for (int mask = 0; mask < (1 << n); mask++) {
            vector<int> indices;
            for (int i = 0; i < n; i++) {
                if (mask & (1 << i)) indices.push_back(i);
            }

            if (!isNonDecreasing(s, indices)) continue;
            if (isPalindrome(s, indices)) {
                cout << indices.size() << "\n";
                for (int idx : indices) cout << idx + 1 << " ";
                if(indices.size() > 0) cout << "\n";
                found = true;
                break;
            }
        }

        if (!found) cout << -1 << "\n";
    }

    return 0;
}
