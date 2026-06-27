
// #include<bits/stdc++.h>
// using namespace std;
// using pll = pair<long long, long long>;
// vector<vector<int>>dp;
// const int LOG = 30;// enough for k upto 1e9 //(2^30>1e9)
// vector<vector<int>> up; //up[i][j] planet after 2^i jumps from j
// void build(vector<int> &parent) {
// 	int n=parent.size();
// 	up.assign(LOG,vector<int>(n));//up[0][i]=p[i];- where do you land after 2^0 =1 jumps from i

// 	//base case 2^0=1 jumps
// 	for(int i=0; i<n; i++) {
// 		up[0][i]=parent[i];
// 	}

// 	//fill binary lifting table
// 	for(int i=1; i<LOG; i++) {
// 		for(int j=0; j<n; j++) {
// 			up[i][j]=up[i-1][up[i-1][j]];//this means to find 2^ith jump from node j;
// 			// first jump 2^(i-1) from j, then again jump 2^(i-1) again from that location
// 			// thus we compute  up[1][i]= 2 jump from i;
// 			//                  up[2][i]=4 jumps from i;
// 		}
// 	}
// }


// void query(int start,int dest,vector<int> &parent) {
	    
//     vector<int> vis(parent.size(), 0);
// 	for(int j=1;; j++) {
// 	    int cur=start;
// 		for(int i=0; i<LOG; i++) {
// 			if(j &( 1<<i)) { //if ith bit is set
// 				cur=up[i][cur];
// 			}
// 		}
// 		if(cur==dest){
// 		    cout<<j<<endl;
// 		    return;
// 		}
// 		if(vis[cur]){   // CORRECT cycle detection
//             cout << -1 << endl;
//             return;
//         }
//         vis[cur] = 1;
// 	}
// }
// void call(int n,int q) {
// 	vector<int> parent(n);
// 	for(int i=0; i<n; i++) {
// 		cin>>parent[i];
// 		parent[i]--;//convert to zero based indexing
// 	}
// 	build(parent);
// 	while(q--) {
// 		int a,k;
// 		cin>>a>>k;
// 		query(a-1,k-1,parent);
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

// #include<bits/stdc++.h>
// using namespace std;
// using pll = pair<long long, long long>;
// vector<vector<int>>dp;
// const int LOG = 30;// enough for k upto 1e9 //(2^30>1e9)
// vector<vector<int>> up; //up[i][j] planet after 2^i jumps from j
// void build(vector<int> &parent) {
// 	int n=parent.size();
// 	up.assign(LOG,vector<int>(n));//up[0][i]=p[i];- where do you land after 2^0 =1 jumps from i

// 	//base case 2^0=1 jumps
// 	for(int i=0; i<n; i++) {
// 		up[0][i]=parent[i];
// 	}

// 	//fill binary lifting table
// 	for(int i=1; i<LOG; i++) {
// 		for(int j=0; j<n; j++) {
// 			up[i][j]=up[i-1][up[i-1][j]];//this means to find 2^ith jump from node j;
// 			// first jump 2^(i-1) from j, then again jump 2^(i-1) again from that location
// 			// thus we compute  up[1][i]= 2 jump from i;
// 			//                  up[2][i]=4 jumps from i;
// 		}
// 	}
// }


// void query(int start,int dest,vector<int> &parent) {

//     vector<int> vis(parent.size(), 0);
// 	for(int j=1;; j++) {
// 	    int cur=start;
// 		for(int i=0; i<LOG; i++) {
// 			if(j &( 1<<i)) { //if ith bit is set
// 				cur=up[i][cur];
// 			}
// 		}
// 		if(cur==dest){
// 		    cout<<j<<endl;
// 		    return;
// 		}
// 		if(vis[cur]){   // CORRECT cycle detection
//             cout << -1 << endl;
//             return;
//         }
//         vis[cur] = 1;
// 	}
// }
// void call(int n,int q) {
// 	vector<int> parent(n);
// 	for(int i=0; i<n; i++) {
// 		cin>>parent[i];
// 		parent[i]--;//convert to zero based indexing
// 	}
// 	build(parent);
// 	while(q--) {
// 		int a,k;
// 		cin>>a>>k;
// 		query(a-1,k-1,parent);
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

#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;
using ll=long long ;
using vll = vector<ll>;
using vii = vector<int>;
int mod=1e9+7;
void help(vector<vector<pll>> &adj) {

	ll n=adj.size();
	vll minfcount(n,LLONG_MAX);
	vll maxfcount(n,0);
	vll count(n,0);

	vector<long long> dist(n+1,LLONG_MAX);
	dist[1]=0;
	priority_queue<vector<ll>,vector<vector<ll>>,greater<vector<ll>>> pq;
	pq.push({0,1,0});//weight, node, count
	count[1] = 1;
	minfcount[1] = 0;
	maxfcount[1] = 0;

	while(!pq.empty()) {
		auto cur=pq.top();
		pq.pop();
		long long  w=cur[0],u=cur[1],c=cur[2];
		//	cout<<1<<"   " <<w<<" "<<u<<" "<<c<<endl;

		//	cout<<2<<"   " <<minprice[u]<<" "<<count[u]<<" "<<minfcount[u]<<" "<<maxfcount[u]<<endl;
		if(w > dist[u]) continue;

		//cout<<3<<"   " <<minprice[u]<<" "<<count[u]<<" "<<minfcount[u]<<" "<<maxfcount[u]<<endl;
		for(auto [v, wt] : adj[u]) {
			if(dist[v] > w + wt) {               // strict: reset v's values
				dist[v]      = w + wt;
				count[v]     = count[u];
				minfcount[v] = minfcount[u] + 1;
				maxfcount[v] = maxfcount[u] + 1;
				pq.push({dist[v], v, 0});        // c unused now
			}
			else if(dist[v] == w + wt) {         // tie: accumulate into v, NO push
				count[v]     = (count[v] + count[u]) % mod;
				minfcount[v] = min(minfcount[v], minfcount[u] + 1);
				maxfcount[v] = max(maxfcount[v], maxfcount[u] + 1);
			}
		}
	}
	cout<<dist[n-1]<<" "<<count[n-1]<<" "<<minfcount[n-1]<<" "<<maxfcount[n-1]<<endl;

}

void call(ll n, ll m) {
	vector<vector<pll>> adj(n + 1);
	for (ll i = 0; i < m; i++) {
		ll a, b,c;
		cin >> a >> b>>c;
		adj[a].push_back({b,c});
	}
	help(adj);

}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	ll n, m;
	cin >> n >> m;
	call(n, m);
	return 0;
}