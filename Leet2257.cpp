#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*

    We are given a grid.. 
    alongside grid we also have two arrays which are guards and walls
    => A guard can see from its position to top, right, left, and down, which then those areas are known as 
       guarded.
    => There are also walls which block the vision of the guards.
    => Now, the blocks which are not guarded by any of them are known as un-guarded.
    => We need to count those un-guarded cells only.

*/

// Small Observations
/*

    1. All positions in guards and walls arrays are unique.

*/

// Thoughts
/*

    => A BFS would work, but it’s overkill here because guards’ vision only extends in straight lines.
    => Instead, we can perform four directional sweeps (up, down, left, right) from each guard until we hit a wall or another guard.
    => We’ll mark guarded cells as visited.
    => Finally, count how many cells remain unvisited (not a wall, not a guard, not guarded).

*/

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int m, n;
        cin >> m >> n;

        // 0 = empty, 1 = wall, 2 = guard, 3 = guarded
        vector<vector<int>> grid(m, vector<int>(n, 0));

        int gl, wl;
        cin >> gl >> wl;

        vector<vector<int>> guards(gl, vector<int>(2));
        vector<vector<int>> walls(wl, vector<int>(2));

        for (int i = 0; i < gl; i++) cin >> guards[i][0] >> guards[i][1];
        for (int i = 0; i < wl; i++) cin >> walls[i][0] >> walls[i][1];

        // Mark guards and walls on the grid
        for (auto &w : walls) grid[w[0]][w[1]] = 1;
        for (auto &g : guards) grid[g[0]][g[1]] = 2;

        auto markGuared = [&](int r, int c, int dr, int dc) {
            int nr = r + dr, nc = c + dc;
            while (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                if (grid[nr][nc] == 1 || grid[nr][nc] == 2) break; 
                if (grid[nr][nc] == 0) grid[nr][nc] = 3;           
                nr += dr;
                nc += dc;
            }
        };

        for (auto &g : guards) {
            int r = g[0], c = g[1];
            markGuared(r, c, -1, 0); 
            markGuared(r, c, 1, 0);  
            markGuared(r, c, 0, -1); 
            markGuared(r, c, 0, 1);  
        }
        int count = 0;
        for (int i = 0; i < m; i++) {
            for(int j = 0; j < n; j++) {
                if(!grid[i][j]) count++;
            }
        }

        cout << count << endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
