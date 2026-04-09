#include <iostream>
#include <vector>
#include <set>

using namespace std;

void solve() {
    int N;
    cin >> N;
    set<int> colors;
    for (int i = 0; i < N; ++i) {
        int color;
        cin >> color;
        colors.insert(color);
    }
    cout << colors.size() << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}