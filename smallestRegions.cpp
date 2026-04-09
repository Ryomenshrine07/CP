#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'

// Problem Statement
/*
Given n rectangles placed inside a larger outer rectangle,
find the smallest possible sub-rectangle area inside the outer one
that does not intersect any of the inner rectangles.
*/

// Small Observations
/*
- A vertical or horizontal cut is valid only if it doesn’t pass through any existing rectangle.
- By checking all valid cut coordinates, we can form smaller subrectangles.
- Among all subrectangles, the one with the smallest area is our answer.
*/

// Thoughts
/*
1. For each coordinate between the outer rectangle’s x and y limits:
   - Check if a vertical/horizontal cut can be placed.
2. Combine all valid x and y coordinates with borders.
3. Compute the minimum possible rectangle area between consecutive valid cuts.
*/


bool isValidCut(char axis, int coord, const vector<array<int, 4>>& rects) {
    for (auto& r : rects) {
        int x1 = r[0], y1 = r[1], x2 = r[2], y2 = r[3];
        if (axis == 'x' && x1 < coord && coord < x2) return false;
        if (axis == 'y' && y1 < coord && coord < y2) return false;
    }
    return true;
}


int smallestFreeArea(const vector<array<int, 4>>& rects, const array<int, 4>& outerRect) {
    int x1 = outerRect[0], y1 = outerRect[1], x2 = outerRect[2], y2 = outerRect[3];

    vector<int> validX, validY;

    for (int x = x1 + 1; x < x2; ++x)
        if (isValidCut('x', x, rects))
            validX.push_back(x);

    for (int y = y1 + 1; y < y2; ++y)
        if (isValidCut('y', y, rects))
            validY.push_back(y);

    vector<int> xs = {x1};
    xs.insert(xs.end(), validX.begin(), validX.end());
    xs.push_back(x2);

    vector<int> ys = {y1};
    ys.insert(ys.end(), validY.begin(), validY.end());
    ys.push_back(y2);

    int minArea = (x2 - x1) * (y2 - y1);
    for (int i = 1; i < (int)xs.size(); ++i) {
        for (int j = 1; j < (int)ys.size(); ++j) {
            int area = (xs[i] - xs[i - 1]) * (ys[j] - ys[j - 1]);
            minArea = min(minArea, area);
        }
    }
    return minArea;
}

void solve() {
    int n;
    cin >> n;
    vector<array<int, 4>> rects(n);
    for (int i = 0; i < n; ++i)
        cin >> rects[i][0] >> rects[i][1] >> rects[i][2] >> rects[i][3];

    array<int, 4> outer;
    cin >> outer[0] >> outer[1] >> outer[2] >> outer[3];

    cout << smallestFreeArea(rects, outer) << endl;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
