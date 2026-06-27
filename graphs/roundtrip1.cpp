#include<bits/stdc++.h>
using namespace std;

vector<int> ans;

bool dfs(int node,
         int parent,
         vector<int> &vis,
         vector<int> &path,
         vector<vector<int>> &adj) {

    vis[node] = 1;
    path.push_back(node);

    for (auto nbr : adj[node]) {

        if (nbr == parent) continue; // ignore parent

        if (!vis[nbr]) {
            if (dfs(nbr, node, vis, path, adj)) return true;
        }
        else {
            // store full path + nbr (your idea)
            
            //  not the parent and also visited marked, therefore cycle
            path.push_back(nbr);
            ans = path;
            return true;
        }
    }

    path.pop_back();
    return false;
}

void call(int n,int m) {
    vector<vector<int>> adj(n + 1);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> vis(n+1,0);
    vector<int> path;

    bool cycle = false;

    for (int i = 1; i <= n; i++) {
        if (!vis[i]) {
            if (dfs(i, -1, vis, path, adj)) {
                cycle = true;
                break;
            }
        }
    }

    if (!cycle) {
        cout << "IMPOSSIBLE\n";
        return;
    }

    // 🔥 YOUR extraction logic here
    int last = ans.back();
    int start = -1;

    for (int i = 0; i < ans.size(); i++) {
        if (ans[i] == last) {
            start = i;
            break;
        }
    }

    cout << ans.size() - start << "\n";

    for (int i = start; i < ans.size(); i++) {
        cout << ans[i] << " ";
    }
    cout << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    call(n, m);
    return 0;
}