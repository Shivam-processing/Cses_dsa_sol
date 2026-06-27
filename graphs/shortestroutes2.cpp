#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;
using pii = pair<int,int>;
using ll=long long ;

const ll INF = 1e18;

void call(int n, int m,int q) {
    ll mat[501][501];

    for (int i = 1; i <= n; i++) {
        for(int j = 1; j <= n; j++) {
            mat[i][j] = INF;
        }
    }

    for(int i = 1; i <= n; i++) {
        mat[i][i] = 0;
    }

    for(int i = 0; i < m; i++) {
        ll u, v, w;
        cin >> u >> v >> w;
        mat[u][v] = min(mat[u][v], w);
        mat[v][u] = min(mat[v][u], w);
    }

    for(int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            for(int j = 1; j <= n; j++) {
                if(mat[i][k] != INF && mat[k][j] != INF)
                    mat[i][j] = min(mat[i][j], mat[i][k] + mat[k][j]);
            }
        }
    }

    while(q--) {
        ll u, v;
        cin >> u >> v;
        if(mat[u][v] == INF) cout << -1 << '\n';
        else cout << mat[u][v] << '\n';
    }
}


int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	int n, m,q;
	cin >> n >> m>>q;
	call(n, m,q);
	return 0;
}