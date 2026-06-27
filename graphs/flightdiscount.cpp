#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;

const long long INF = 1e18;

void call(int n, int m) {
    vector<vector<long long>> dist(n + 1, (vector<long long > (2,INF)));
    vector<vector<pll>> adj(n + 1);

    for (int i = 0; i < m; i++) {
        long long a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({c, b});
    }

    int src = 1;
    priority_queue<vector<long long >, vector<vector<long long >>, greater<vector<long long >>> pq;

    dist[src][0] = 0;
    pq.push({0, src,0});//dist,node,discountdone

    while (!pq.empty()) {
        auto v = pq.top(); pq.pop();
        long long  d=v[0];
        int u=v[1];
        int f=v[2];
        if (d > dist[u][f]) continue;
        for (auto [w, v] : adj[u]) {
            if (dist[u][f] + w < dist[v][f]) {//coupon not used on cur edge
                dist[v][f] = dist[u][f] + w;
                pq.push( {dist[v][f], v,f} );
            }
            if(f==0 && (dist[u][0] + w/2 < dist[v][1])){ // this condition used because a coupon cant be used on already couponed path and 
                dist[v][1] = dist[u][0] + w/2;// f=1 and coupon is now applied
                pq.push({dist[v][1], v,1});
            }
        }
    }

    cout<<dist[n][1]<<endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    call(n, m);
    return 0;
}