#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'

// Problem Statement
/*
We are given N orders. Each order has:
1. arrival time
2. duration (service time)
3. vip (priority flag)
We need to simulate the process of serving these orders using one service point.

Rules:
- Orders arrive at their given arrival time.
- Among waiting orders, the one with higher VIP is served first.
- If VIPs are equal, earlier arrival order goes first.
- If arrivals equal, shorter duration goes first.
- If all equal, smaller index order goes first.

We must output the maximum number of waiting orders (max chairs needed).
*/

// Small Observations
/*
- Orders are sorted by arrival time.
- A priority queue handles which order to serve next.
- We move through time, processing arrivals and serving one order at a time.
- Track the maximum size of the priority queue at any point.
*/

// Thoughts
/*
1. Sort orders by arrival time.
2. Use a priority queue to pick next order by VIP > arrival > duration > index.
3. Each time we serve an order:
   - Advance time to max(current_time, order.arrival).
   - Serve it for "duration" units.
   - Add all orders that arrive during that period.
   - Track maximum waiting queue size.
*/

struct Order {
    int arrival, duration, vip, index;
};

void solve() {
    int N;
    cin >> N;

    vector<Order> orders(N);
    for (int i = 0; i < N; i++) {
        cin >> orders[i].arrival >> orders[i].duration >> orders[i].vip;
        orders[i].index = i;
    }

    sort(orders.begin(), orders.end(), [](const Order& a, const Order& b) {
        return a.arrival < b.arrival;
    });

    auto cmp = [](const Order& a, const Order& b) {
        if (a.vip != b.vip) return a.vip < b.vip;           
        if (a.arrival != b.arrival) return a.arrival > b.arrival; 
        if (a.duration != b.duration) return a.duration > b.duration; 
        return a.index > b.index;                           
    };

    priority_queue<Order, vector<Order>, decltype(cmp)> pq(cmp);

    int time = 0, idx = 0, maxChairs = 0;

    while (idx < N || !pq.empty()) {
        
        if (pq.empty()) {
            time = orders[idx].arrival;
        }

        while (idx < N && orders[idx].arrival <= time) {
            pq.push(orders[idx]);
            idx++;
        }

        Order curr = pq.top();
        pq.pop();

        time = max(time, curr.arrival);
        int endTime = time + curr.duration;

        while (idx < N && orders[idx].arrival <= endTime) {
            pq.push(orders[idx]);
            idx++;
        }

        maxChairs = max(maxChairs, (int)pq.size());
        time = endTime;
    }

    cout << maxChairs << endl;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
