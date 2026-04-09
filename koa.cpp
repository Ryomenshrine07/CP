#include <iostream>
#include <vector>

using namespace std;

/**
 * Logic: 
 * Total Triangles = nC3
 * A non-monochromatic triangle has exactly two vertices where a Red edge 
 * and a Blue edge meet.
 * Non-monochromatic Triangles = [Sum over all nodes: (Red_Degree * Blue_Degree)] / 2
 * Monochromatic = Total - Non-monochromatic
 */

int main() {
    // Optimizing I/O operations
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    long long N, M;
    if (!(cin >> N >> M)) return 0;

    // We only need to track the degree of one color (Red)
    vector<long long> red_degree(N + 1, 0);

    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        // Increment degree for both nodes of the red edge
        if (u >= 1 && u <= N) red_degree[u]++;
        if (v >= 1 && v <= N) red_degree[v]++;
    }

    // 1. Calculate Total Triangles: N*(N-1)*(N-2) / 6
    long long total_triangles = N * (N - 1) * (N - 2) / 6;

    // 2. Calculate Non-monochromatic triangles
    long long mixed_corners_sum = 0;
    for (int i = 1; i <= N; ++i) {
        long long d_red = red_degree[i];
        long long d_blue = (N - 1) - d_red;
        mixed_corners_sum += (d_red * d_blue);
    }

    // Every non-monochromatic triangle has exactly two 'mixed' vertices
    long long non_monochromatic = mixed_corners_sum / 2;

    // 3. Subtract to find monochromatic triangles
    long long monochromatic = total_triangles - non_monochromatic;

    // 4. Handle the modulo requirement
    long long MOD = 1000000007;
    cout << (monochromatic % MOD) << endl;

    return 0;
}