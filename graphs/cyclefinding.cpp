#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;
const long long INF = 1e18;

void call(int n, int m) {
    vector<long long> dist(n + 1, 0);//////BIG change , not initialising with inf
    vector<vector<pll>> adj(n + 1);
    vector<int> parent(n + 1, -1);      // Fix 2: -1 not i, declared early

    for (int i = 0; i < m; i++) {
        long long a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({c, b});
    }


    // V-1 passes
    for(int i = 1; i <= n-1; i++){
        for(int j = 1; j < (int)adj.size(); j++){
            for(auto [d, u] : adj[j]){
                if(dist[u] > dist[j] + d){
                    dist[u] = dist[j] + d;
                    parent[u] = j;       // Fix 1: track parent in V-1 too
                }
            }
        }
    }

    // V-th pass
    bool iscycle = false;
    int start = -1;
    for(int j = 1; j < (int)adj.size(); j++){   // Fix 3: adj.size() not n
        for(auto [d, u] : adj[j]){
            if(dist[j] != INF && dist[u] > dist[j] + d){
                dist[u] = dist[j] + d;
                parent[u] = j;
                iscycle = true;
                start = u;
            }
        }
    }

    if(!iscycle){
        cout << "NO" << endl;
        return;
    }

    // Fix 4: walk n steps to land inside cycle
    int x = start;
    for(int i = 0; i < n; i++) x = parent[x];
    start = x;

    // Fix 5: do-while starting from start itself
    vector<int> path;
    int temp = start;
    do {
        path.push_back(temp);
        temp = parent[temp];
    } while(temp != start);
    path.push_back(start);    // close the cycle

    cout << "YES" << endl;
    reverse(path.begin(), path.end());
    for(int i : path) cout << i << " ";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    call(n, m);
    return 0;
}