

#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;
using ll=long long ;
using vll = vector<ll>;
using vii = vector<int>;
int mod=1e9+7;
void help(vector<vector<pll>> &adj) {

	ll n=adj.size();
	vll minprice(n,LLONG_MAX);
	vll minfcount(n,LLONG_MAX);
	vll maxfcount(n,0);
	vll count(n,0);

	vector<long long> dist(n+1,LLONG_MAX);
	dist[1]=0;
	priority_queue<vector<ll>,vector<vector<ll>>,greater<vector<ll>>> pq;
	pq.push({0,1,0});//weight, node, count
	while(!pq.empty()) {
		vll cur=pq.top();
		pq.pop();
		long long  w=cur[0],u=cur[1],c=cur[2];
	//	cout<<1<<"   " <<w<<" "<<u<<" "<<c<<endl;
	//	cout<<2<<"   " <<minprice[u]<<" "<<count[u]<<" "<<minfcount[u]<<" "<<maxfcount[u]<<endl;
		if(w==LLONG_MAX) continue;
		if(minprice[u]==dist[u]) {
			count[u]=(count[u]+1)%mod;
			minfcount[u]=min(minfcount[u],c);
			maxfcount[u]=max(maxfcount[u],c);
		}
		else if(minprice[u]>dist[u]) {
			count[u]=1;
			minprice[u]=dist[u];
			minfcount[u]=c;
			maxfcount[u]=c;
		}
		//cout<<3<<"   " <<minprice[u]<<" "<<count[u]<<" "<<minfcount[u]<<" "<<maxfcount[u]<<endl;
		for(auto [v,wt]: adj[u]) {
			if(dist[v]>=w+wt) {
				dist[v]=w+wt;
				pq.push({dist[v],v,c+1});

			}

		}
	}
	cout<<minprice[n-1]<<" "<<count[n-1]<<" "<<minfcount[n-1]<<" "<<maxfcount[n-1]<<endl;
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