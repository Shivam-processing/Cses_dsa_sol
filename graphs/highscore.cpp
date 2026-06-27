#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;

const long long INF = 1e18;

void call(int n, int m) {
    // ✅ CHANGED: Initialize with -INF instead of INT_MIN to match your check later
    // and prevent any weird underflow behavior.
    vector<long long> dist(n + 1, -INF); 
    
    vector<vector<pll>> adj(n + 1);
    
    // ✅ NEW: We need a reverse graph to walk backward from room n
    vector<vector<int>> adj_rev(n + 1); 

    for (int i = 0; i < m; i++) {
        long long a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({c, b});
        
        // ✅ NEW: Store the reverse tunnel (from b back to a)
        adj_rev[b].push_back(a); 
    }
    
    // ---------------------------------------------------------
    // ✅ NEW STEP: Backward BFS to find all rooms that can reach n
    // ---------------------------------------------------------
    vector<bool> can_reach_n(n + 1, false);
    queue<int> q;
    
    q.push(n);
    can_reach_n[n] = true;

    while(!q.empty()) {
        int curr = q.front();
        q.pop();
        
        // Explore all rooms that have a tunnel leading TO 'curr'
        for(int neighbor : adj_rev[curr]) {
            if(!can_reach_n[neighbor]) {
                can_reach_n[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
    
    // ---------------------------------------------------------
    // STANDARD BELLMAN-FORD (n-1 times for longest path)
    // ---------------------------------------------------------
    dist[1] = 0; 
    for(int i = 0; i < n - 1; i++){
        for(int j = 1; j <= n; j++){
            if(dist[j] == -INF) continue;  // Skip unvisited
            for(auto [weight, neighbor] : adj[j]){
                if(dist[neighbor] < dist[j] + weight){
                    dist[neighbor] = dist[j] + weight;
                }
            }
        }
    }

    // ---------------------------------------------------------
    // ✅ NEW STEP: The n-th loop to check for useful positive cycles
    // ---------------------------------------------------------
    bool infinite_score = false;
    
    for(int j = 1; j <= n; j++){
        if(dist[j] == -INF) continue; 
        
        for(auto [weight, neighbor] : adj[j]){
            if(dist[neighbor] < dist[j] + weight){
                // We found a score that is STILL increasing!
                // But does this room actually lead to the exit?
                if(can_reach_n[neighbor]) {
                    infinite_score = true;
                    break; // We found an infinite path, no need to check more
                }
            }
        }
        if(infinite_score) break; 
    }

    // ---------------------------------------------------------
    // FINAL OUTPUT
    // ---------------------------------------------------------
    if (infinite_score) {
        cout << -1 << "\n";
    } else {
        cout << dist[n] << "\n";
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