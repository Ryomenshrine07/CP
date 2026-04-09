#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/**
 * The problem asks for the number of players who can possibly win.
 * A player wins if they eat the last dish.
 * Since players eat one dish per turn in a circular order (skipping if empty),
 * only players with the maximum number of dishes (max(a_i)) can stay in the 
 * game until the very end. 
 * Any player with the maximum number of dishes can be the winner depending 
 * on who starts the game.
 */
void solve() {
    int n;
    if (!(cin >> n)) return;
    
    vector<long long> a(n);
    long long max_dishes = 0;
    
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        if (a[i] > max_dishes) {
            max_dishes = a[i];
        }
    }
    
    int possible_winners = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] == max_dishes) {
            possible_winners++;
        }
    }
    
    cout << possible_winners << "\n";
}

int main() {
    // Optimize standard I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        solve();
    }
    return 0;
}