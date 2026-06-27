#include<bits/stdc++.h>
using namespace std;

void dfs(int i, vector<vector<int>>& adj, vector<int>& vis) {
    vis[i] = 1;
    for (int u : adj[i])
        if (!vis[u]) dfs(u, adj, vis);
}

void call(int n, int m) {
    vector<vector<int>> adj(n + 1), radj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        radj[b].push_back(a);   // reversed edge
    }

    // Check: can we reach every city FROM city 1?
    vector<int> vis(n + 1, 0);
    dfs(1, adj, vis);
    for (int i = 1; i <= n; i++) {
        if (!vis[i]) { 
            cout << "NO\n" << 1 << " " << i << "\n";
            return;
        }
    }

    // Check: can city 1 be reached FROM every city?
    // Equivalent to: can we reach every city from 1 in the REVERSED graph
    fill(vis.begin(), vis.end(), 0);
    dfs(1, radj, vis);
    for (int i = 1; i <= n; i++) {
        if (!vis[i]) {
            cout << "NO\n" << i << " " << 1 << "\n";
            return;
        }
    }

    cout << "YES\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    call(n, m);
    return 0;
}