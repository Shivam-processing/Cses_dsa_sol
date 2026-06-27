#include <iostream>
#include<bits/stdc++.h>
using namespace std;

//
void call(int n,int m) {
	vector<vector<int>> adj(n+1);
	for(int i=0; i<m; i++) {
		int a,b;
		cin>>a>>b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}

	int count=0;
	vector<bool> vis(n+1,false);
	vector<int> parent(n+1,-1);

	queue<int>q;
	q.push(1);
	vis[1]=true;


	while(!q.empty()) {
		int cur=q.front();
		q.pop();
		if(cur==n) break;
		for(int i=0; i<adj[cur].size(); i++) {
			if(!vis[adj[cur][i]]) {
				q.push(adj[cur][i]);
				vis[adj[cur][i]] = true;
				parent[adj[cur][i]]=cur;
			}
		}
	}
	if(parent[n]==-1) {
		cout<<"IMPOSSIBLE"<<endl;
		return ;
	}
	vector<int> path;
	int temp = n;
	while(temp != -1) {
		path.push_back(temp);
		temp = parent[temp];
	}
	reverse(path.begin(), path.end());

	cout << path.size() << "\n";
	for(int x : path) cout << x << " ";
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
