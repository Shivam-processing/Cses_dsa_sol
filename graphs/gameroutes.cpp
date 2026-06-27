
#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;

const int mod = 1e9 +7;

void call(int n, int m) {
	vector<vector<int>> adj(n + 1);

	for (int i = 0; i < m; i++) {
		long long a, b;
		cin >> a >> b;
		adj[a].push_back(b);
	}

	//step1 topological sort-kahns algo
	vector<int> indegree(n+1,0);
	for(int i=1; i<=n; i++) {
		for(auto v:adj[i]) {
			indegree[v]++;
		}
	}
	queue<int>q;
	vector<int> order;

	for(int i=1; i<=n; i++) {

		if(indegree[i]==0) {
			q.push(i);
		}

	}

	while(!q.empty()) {
		int u=q.front();
		q.pop();
		order.push_back(u);
		for(auto v: adj[u]) {
			indegree[v]--;
			if(indegree[v]==0) q.push(v);
		}
	}


	//step 2 longest path dp on topologigical sorted
	vector<int> dp(n+1,0);
	dp[1]=1;


	for(int u:order) {
		for (auto v : adj[u]) {
			dp[v] = (dp[u] + dp[v])%mod;
		}
	}
	
	
	
	cout<<dp[n]<<endl;



}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	int n, m;
	cin >> n >> m;
	call(n, m);
	return 0;
}