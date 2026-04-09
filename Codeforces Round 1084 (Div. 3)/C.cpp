#include <iostream>
#include <vector>
#include <string>

using namespace std;

/**
 * Solves a single test case.
 */
void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    // A pair removal always removes 2 characters.
    // Strings with an odd length can never be fully cleared.
    if (n % 2 != 0) {
        cout << "NO" << endl;
        return;
    }

    // Use a vector as a stack to simulate character pairing.
    vector<char> st;
    for (char c : s) {
        // If current char matches the top, they are "effectively adjacent"
        // and can be removed (turned into *).
        if (!st.empty() && st.back() == c) {
            st.pop_back();
        } else {
            // Otherwise, we must wait to find a match for this char.
            st.push_back(c);
        }
    }

    // If the stack is empty, every character found its partner.
    if (st.empty()) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
}

int main() {
    // Speed up I/O operations
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        solve();
    }
    return 0;
}