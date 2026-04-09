#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*
    Find maximum set of non-overlapping triangles on 3n×3n grid,
    each with area exactly 1/2.
*/

// Small Observations
/*
    Area 1/2 triangles are the smallest on integer grids.
    Can tile with right triangles: (x,y), (x+1,y), (x,y+1) has area 1/2.
    Each 1×1 square gives 2 triangles.
*/

// Thoughts
/*
    Pattern: tile 3×3 blocks, each block has 2n² triangles.
    For 3n×3n grid, we have n² blocks of 3×3, giving 2n² triangles total.
*/

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        
        vector<array<int, 6>> triangles;
        
        // Pattern: 3 triangles per 3×3 block
        for (int bx = 0; bx < n; bx++) {
            for (int by = 0; by < n; by++) {
                int x = bx * 3 + 1;
                int y = by * 3 + 1;
                
                // Triangle 1: bottom-left
                triangles.push_back({x, y, x+1, y, x, y+1});
                
                // Triangle 2: top-right
                triangles.push_back({x+2, y+2, x+2, y+3, x+3, y+2});
                
                // Triangle 3: middle-left
                triangles.push_back({x+1, y+2, x+2, y+2, x+1, y+3});
            }
        }
        
        cout << triangles.size() << endl;
        for (auto& tri : triangles) {
            cout << tri[0] << " " << tri[1] << " " 
                 << tri[2] << " " << tri[3] << " " 
                 << tri[4] << " " << tri[5] << endl;
        }
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
