// #include<bits/stdc++.h>
// using namespace std;
// using pll = pair< int,  int>;

// const long long INF = 1e18;

// void call(int n, int m) {
// 	vector<int> count(n + 1, 0);
// 	vector<vector<int>> adj(n + 1);
// 	vector<int> parent(n+1);

// 	for (int i = 0; i < m; i++) {
// 		long long a, b;
// 		cin >> a >> b;
// 		adj[a].push_back(b);
// 	}

// 	int src = 1;
// 	priority_queue<pll, vector<pll>> pq;

// 	count[src] = 1;
// 	pq.push({1, src});

// 	while (!pq.empty()) {
// 		auto [d, u] = pq.top();
// 		pq.pop();
// 		if (d < count[u]) continue;
// 		for (auto v : adj[u]) {
// 			if (count[u] + 1 > count[v]) {
// 				parent[v]=u;
// 				count[v] = count[u] + 1;
// 				pq.push({count[v], v});
// 			}
// 		}
// 	}
// 	if(count[n]==0) {
// 		cout<<"IMPOSSIBLE";
// 		return ;
// 	}
// 	vector<int> path;
// 	int temp=n;
// 	while(temp != 1) {
// 		path.push_back(temp);
// 		temp = parent[temp];
// 	}
// 	path.push_back(1);   // add source explicitly
// 	cout << path.size() << "\n";
// 	for(int i=path.size()-1; i>=0; i--) {
// 		cout<<path[i]<<" ";
// 	}


// }

// int main() {
// 	ios::sync_with_stdio(false);
// 	cin.tie(NULL);
// 	int n, m;
// 	cin >> n >> m;
// 	call(n, m);
// 	return 0;
// }



//ABOVE SOLUTION GIVES TLE AS ITS TC IS O(M*N);
//BELOW SOLUTION IS O(M+N) AS  
//Each node enters queue once
//Each edge is processed once


#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;

const long long INF = 1e18;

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
	vector<int> dp(n+1,INT_MIN);
	vector<int> parent(n+1,-1);
	dp[1]=0;


	for(int u:order) {
		if(dp[u]==INT_MIN) continue;
		for (auto v : adj[u]) {
			if (dp[u] + 1 > dp[v]) {
				parent[v]=u;
				dp[v] = dp[u] + 1;
			}
		}
	}
	
	//step 3 check if path exist
	if(dp[n]==INT_MIN) {
	    cout<<"IMPOSSIBLE";
		return ;
	}

    //step 4, reconstructing path
	vector<int> path;
	int temp=n;
	while(temp != -1) {
		path.push_back(temp);
		temp = parent[temp];
	}
	
	cout << path.size() << "\n";
	for(int i=path.size()-1; i>=0; i--) {
		cout<<path[i]<<" ";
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