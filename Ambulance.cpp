#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <climits>
using namespace std;
struct Visit {
    int node;
    long long time;
    bool operator<(const Visit& other) const {
        return time > other.time;
    }
};

void printPath(int end, const vector<int>& parent) {
    stack<int> order;
    while (end >= 0) {
        order.push(end);
        end = parent[end];
    }
    cout << "Route: ";
    while (!order.empty()) {
        cout << order.top();
        order.pop();
        if (!order.empty()) cout << " -> ";
    }
    cout << '\n';
}

int main() {
    int v, e, source, target;
    if (!(cin >> v >> e)) return 0;
    vector<vector<pair<int,int>>> city(v);
    for (int i = 0; i < e; ++i) {
        int x, y, duration;
        cin >> x >> y >> duration;
        city[x].emplace_back(y, duration);
        city[y].emplace_back(x, duration);
    }
    cin >> source >> target;
    vector<long long> times(v, LLONG_MAX);
    vector<bool> settled(v);
    vector<int> parent(v, -1);
    priority_queue<Visit> pending;
    pending.push({source, 0});
    times[source] = 0;
    while (!pending.empty()) {
        Visit current = pending.top();
        pending.pop();
        int u = current.node;
        if (settled[u]) continue;
        settled[u] = true;
        if (u == target) {
            cout << "Shortest Travel Time: " << times[u] << " minutes\n";
            printPath(u, parent);
            return 0;
        }
        for (auto road : city[u]) {
            int next = road.first;
            long long arrival = current.time + road.second;
            if (!settled[next] && arrival < times[next]) {
                parent[next] = u;
                times[next] = arrival;
                pending.push({next, arrival});
            }
        }
    }
    cout << "No route available\n";
}