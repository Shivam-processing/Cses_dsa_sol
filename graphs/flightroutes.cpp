#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;

const long long INF = 1e18;

void call(int n, int m,int k) {
    vector<vector<long long>> dist(n + 1);
    vector<vector<pll>> adj(n + 1);

    for (int i = 0; i < m; i++) {
        long long a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({c, b});
    }

    int src = 1;
    priority_queue<pll, vector<pll>, greater<pll>> pq;

    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if(dist[u].size()>=k) continue;
        dist[u].push_back(d);
        for (auto [w, v] : adj[u]) {
                pq.push({d+w, v});
            
        }
    }

    for (int i = 0; i <k; i++) {
        cout <<dist[n][i] << " ";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m,k;
    cin >> n >> m>>k;
    call(n, m,k);
    return 0;
}