#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'

const double EPS = 1e-8;
const double PI = acos(-1.0);

struct Point {
    double x, y;
    Point() {}
    Point(double x, double y): x(x), y(y) {}

    bool operator<(const Point &p) const {
        if (fabs(x - p.x) > EPS) return x < p.x;
        return y < p.y;
    }
    bool operator==(const Point &p) const {
        return fabs(x - p.x) < EPS && fabs(y - p.y) < EPS;
    }
};

struct Segment {
    Point p1, p2;
    Segment() {}
    Segment(Point a, Point b): p1(a), p2(b) {}
};

struct Edge {
    int u, v;
    double length;
    Edge(int u, int v, double len): u(u), v(v), length(len) {}
};

double dist(const Point &a, const Point &b) {
    return hypot(a.x - b.x, a.y - b.y);
}

double round2(double x) {
    return round(x * 100.0) / 100.0;
}

bool onSegment(Point p, Point q, Point r) {
    if (q.x < min(p.x, r.x) - EPS || q.x > max(p.x, r.x) + EPS) return false;
    if (q.y < min(p.y, r.y) - EPS || q.y > max(p.y, r.y) + EPS) return false;
    return true;
}

int ort(Point p, Point q, Point r) {
    double val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    if (fabs(val) < EPS) return 0;
    return (val > 0) ? 1 : 2;
}

bool segInter(Point p1, Point q1, Point p2, Point q2, Point &intersect) {
    int o1 = ort(p1, q1, p2);
    int o2 = ort(p1, q1, q2);
    int o3 = ort(p2, q2, p1);
    int o4 = ort(p2, q2, q1);

    if (o1 != o2 && o3 != o4) {
        double a1 = q1.y - p1.y;
        double b1 = p1.x - q1.x;
        double c1 = a1 * p1.x + b1 * p1.y;

        double a2 = q2.y - p2.y;
        double b2 = p2.x - q2.x;
        double c2 = a2 * p2.x + b2 * p2.y;

        double det = a1 * b2 - a2 * b1;
        if (fabs(det) < EPS) return false;

        double x = (b2 * c1 - b1 * c2) / det;
        double y = (a1 * c2 - a2 * c1) / det;
        intersect = Point(round2(x), round2(y));
        return true;
    }

    if (o1 == 0 && onSegment(p1, p2, q1)) { intersect = p2; return true; }
    if (o2 == 0 && onSegment(p1, q2, q1)) { intersect = q2; return true; }
    if (o3 == 0 && onSegment(p2, p1, q2)) { intersect = p1; return true; }
    if (o4 == 0 && onSegment(p2, q1, q2)) { intersect = q1; return true; }

    return false;
}

void solve() {
    int N;
    cin >> N;

    vector<Segment> sticks(N);
    for (int i = 0; i < N; i++) {
        double x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        sticks[i] = Segment(Point(round2(x1), round2(y1)), Point(round2(x2), round2(y2)));
    }

    vector<vector<Point>> pOs(N);
    for (int i = 0; i < N; i++) {
        pOs[i].push_back(sticks[i].p1);
        pOs[i].push_back(sticks[i].p2);
    }

    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            Point inter;
            if (segInter(sticks[i].p1, sticks[i].p2, sticks[j].p1, sticks[j].p2, inter)) {
                bool found_i = false, found_j = false;
                for (auto &p : pOs[i]) if (p == inter) found_i = true;
                for (auto &p : pOs[j]) if (p == inter) found_j = true;
                if (!found_i) pOs[i].push_back(inter);
                if (!found_j) pOs[j].push_back(inter);
            }
        }
    }

    for (int i = 0; i < N; i++) {
        Point base = sticks[i].p1;
        sort(pOs[i].begin(), pOs[i].end(), [&](const Point &a, const Point &b) {
            return dist(base, a) < dist(base, b);
        });

        pOs[i].erase(unique(pOs[i].begin(), pOs[i].end()), pOs[i].end());
    }

    map<Point, int> pointId;
    vector<Point> ap;
    auto getId = [&](Point p) -> int {
        if (pointId.count(p)) return pointId[p];
        int id = (int)ap.size();
        pointId[p] = id;
        ap.push_back(p);
        return id;
    };

    vector<Edge> edges;
    double totalLength = 0.0;
    for (int i = 0; i < N; i++) {
        auto &pts = pOs[i];
        for (int j = 0; j + 1 < (int)pts.size(); j++) {
            int u = getId(pts[j]);
            int v = getId(pts[j + 1]);
            double len = dist(pts[j], pts[j + 1]);
            edges.emplace_back(u, v, len);
            totalLength += len;
        }
    }

    if (ap.empty()) {
        cout << "Abandoned" << endl;
        return;
    }

    int M = (int)ap.size();
    vector<vector<pair<int, double>>> adj(M);
    for (auto &e : edges) {
        adj[e.u].push_back({e.v, e.length});
        adj[e.v].push_back({e.u, e.length});
    }

    vector<int> parent(M, -1);
    vector<bool> vis(M, false);
    vector<int> cycle;

    function<bool(int, int)> dfs = [&](int u, int p) {
        vis[u] = true;
        for (auto [v, len] : adj[u]) {
            if (v == p) continue;
            if (!vis[v]) {
                parent[v] = u;
                if (dfs(v, u)) return true;
            } else {
                cycle.clear();
                cycle.push_back(v);
                int cur = u;
                while (cur != v && cur != -1) {
                    cycle.push_back(cur);
                    cur = parent[cur];
                }
                if (cur == v) {
                    reverse(cycle.begin(), cycle.end());
                    return true;
                }
            }
        }
        return false;
    };

    bool foundCycle = false;
    for (int i = 0; i < M && !foundCycle; i++) {
        if (!vis[i] && dfs(i, -1)) foundCycle = true;
    }

    if (!foundCycle) {
        cout << "Abandoned" << endl;
        return;
    }

    double area = 0.0;
    int sz = (int)cycle.size();
    for (int i = 0; i < sz; i++) {
        Point a = ap[cycle[i]];
        Point b = ap[cycle[(i + 1) % sz]];
        area += a.x * b.y - b.x * a.y;
    }
    area = fabs(area) / 2.0;

    double perimeter = 0.0;
    for (int i = 0; i < sz; i++) {
        Point a = ap[cycle[i]];
        Point b = ap[cycle[(i + 1) % sz]];
        perimeter += dist(a, b);
    }

    double leftover = totalLength - perimeter;
    double circleArea = leftover * leftover / (4.0 * PI);

    if (area > circleArea + EPS) cout << "Kalyan" << endl;
    else cout << "Computer" << endl;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
