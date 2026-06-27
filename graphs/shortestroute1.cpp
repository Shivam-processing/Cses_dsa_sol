#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;

const long long INF = 1e18;

void call(int n, int m) {
    vector<long long> dist(n + 1, INF);
    vector<vector<pll>> adj(n + 1);

    for (int i = 0; i < m; i++) {
        long long a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({c, b});
    }

    int src = 1;
    priority_queue<pll, vector<pll>, greater<pll>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto [w, v] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << (dist[i] == INF ? -1 : dist[i]) << " ";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    call(n, m);
    return 0;
}