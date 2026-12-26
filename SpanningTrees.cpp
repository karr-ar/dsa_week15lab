#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>
#include <set>
#include <climits>
using namespace std;
struct Link { int a, b, cost; };
using Network = vector<vector<pair<int,int>>>;

struct Tree {
    long long sum = 0;
    set<tuple<int,int,int>> chosen;
    void select(int a, int b, int cost) {
        cout << a << " -> " << b << "  (" << cost << ")\n";
        chosen.emplace(min(a,b), max(a,b), cost);
        sum += cost;
    }
};

Tree grow(const Network& roads) {
    int n = roads.size();
    vector<int> from(n, -1);
    vector<long long> key(n, LLONG_MAX);
    vector<bool> inside(n);
    key[n-1] = 0;
    Tree result;
    for (int step = 0; step < n; ++step) {
        int x = -1;
        for (int i = n-1; i >= 0; --i)
            if (!inside[i] && (x < 0 || key[i] < key[x]))
                x = i;
        if (key[x] == LLONG_MAX) break;
        inside[x] = true;
        if (from[x] != -1) result.select(from[x], x, key[x]);
        for (auto [y, price] : roads[x]) {
            if (!inside[y] && price < key[y]) {
                key[y] = price;
                from[y] = x;
            }
        }
    }
    return result;
}

Tree mergeTrees(int n, vector<Link> links) {
    stable_sort(links.begin(), links.end(), [](Link x, Link y) {
        return x.cost < y.cost;
    });
    vector<int> group(n);
    for (int i = 0; i < n; ++i) group[i] = i;
    Tree result;
    for (Link e : links) {
        int old = group[e.a], next = group[e.b];
        if (old == next) continue;
        result.select(e.a, e.b, e.cost);
        for (int& id : group)
            if (id == old) id = next;
        if (int(result.chosen.size()) == n-1) break;
    }
    return result;
}

int main() {
    int vertices, count;
    if (!(cin >> vertices >> count) || vertices <= 0) return 0;
    Network roads(vertices);
    vector<Link> links(count);
    for (auto& e : links) {
        cin >> e.a >> e.b >> e.cost;
        roads[e.a].emplace_back(e.b, e.cost);
        roads[e.b].emplace_back(e.a, e.cost);
    }
    cout << "Prim from " << vertices-1 << '\n';
    Tree first = grow(roads);
    if (int(first.chosen.size()) != vertices-1) {
        cout << "Disconnected graph\n";
        return 0;
    }
    cout << "Prim cost = " << first.sum << "\nKruskal\n";
    Tree second = mergeTrees(vertices, links);
    cout << "Kruskal cost = " << second.sum << '\n';
    cout << "Equal cost? " << (first.sum == second.sum ? "Yes" : "No");
    bool same = first.chosen == second.chosen;
    cout << "\nIdentical edges? " << (same ? "Yes" : "No") << '\n';
}
