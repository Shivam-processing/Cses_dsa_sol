#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;

const long long INF = 1e18;

vector<int> ans;
bool dfs(int i,vector<int> &vis,vector<int> &path,unordered_map<int,int> &mp,vector<vector<int>> &adj) {
	vis[i] = 1;
	path.push_back(i);
	mp[i]++;

	for (auto nbr : adj[i]) {
		if (!vis[nbr]) {
			if (dfs(nbr,vis,path,mp,adj)) return true;
		}
		else if (mp.find(nbr)!=mp.end()) {
			path.push_back(nbr);
			ans=path;
			return true; // cycle found
		}
	}

	path.pop_back();
	mp.erase(i);
	return false;
}
void call(int n,int m) {
	vector<vector<int>> adj(n + 1);

	for (int i = 0; i < m; i++) {
		long long a, b;
		cin >> a >> b;
		adj[a].push_back(b);
	}
	vector<int> vis(n+1,0);
	vector<int> path;
	unordered_map<int,int> mp;
	bool cycle=false;
	for (int i = 1; i <= n; i++) {
		if (!vis[i]) {
			if (dfs(i, vis, path, mp, adj)) {
			    cycle=true;
			    break;}
		}
	}
	if(!cycle) {
		cout<<"IMPOSSIBLE";
		return ;
	}
	int last = ans.back();
	int start=-1;
	for(int i=0; i<ans.size(); i++) {
		if(ans[i]==last) {
			start=i;
			break;
		}
	}
	cout<<ans.size()-start<<endl;
	for(int i=start; i<ans.size(); i++) {
		cout<<ans[i]<<" ";
	}
}


int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	int n, m,k;
	cin >> n >> m;
	call(n, m);
	return 0;
}