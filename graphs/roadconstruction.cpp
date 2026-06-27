
// #include<bits/stdc++.h>
// using namespace std;
// using pll = pair<long long, long long>;

// int c;
// void dfs(int i,vector<vector<int>> & adj,vector<int> & vis){
//     vis[i]=1;
//     c++;
//     for(int u: adj[i]){
//         if(!vis[u]){
//             dfs(u,adj,vis);
//         }
//     }
// }

// pll help(vector<vector<int>> &adj){
//     int count=0;
//     int curmaxsize=0;
//     vector<int> vis(adj.size(),0);
//     for(int i=1;i<adj.size();i++){
//         c=0;
//         if(!vis[i]){
//             dfs(i,adj,vis);
//             count++;
//             curmaxsize=max(curmaxsize,c);
//         }
//     }
//     return {count,curmaxsize};
// }

// void call(int n,int m) {
// 	vector<vector<int>> adj(n+1);
// 	long long  maxsize=0;
// 	for(int i=0; i<m; i++) {
// 	    int a,b;
// 		cin>>a>>b;
// 		adj[a].push_back(b);
// 		adj[b].push_back(a);
// 		auto [count, sz] = help(adj);
// 		maxsize=max(maxsize,sz);
// 		cout<<count<<" "<<maxsize<<endl;
// 	}
//     return ;
// }
// int main() {
// 	ios::sync_with_stdio(false);
// 	cin.tie(NULL);
// 	int n, m;
// 	cin >> n >> m;
// 	call(n, m);
// 	return 0;
// }










///WE CAN USE DSU ALSO 








// APPROACH:
// ---------
// We are adding edges one by one. After each edge, we need to print:
// 1. number of connected components
// 2. size of the largest connected component

// For the FIRST edge:
//   - We run a full DFS on the graph to find all components from scratch
//   - This sets up compid (which component each node belongs to),
//     sz (size of each component), nodes (list of nodes in each component)
//   - maxsize is updated inside help() itself after each dfs call

// For ALL REMAINING edges (a-b):
//   - If a and b are already in the same component, do nothing
//   - Otherwise MERGE the two components:
//       - Find which component is bigger
//       - Move all nodes from the smaller component into the bigger one
//       - Update compid, sz, nodes accordingly
//       - Decrease total component count by 1
//       - Update maxsize right after merge, no need to scan all sizes
//   - This merge is efficient because we always move the SMALLER side,
//     so any single node gets moved at most log(n) times total → O(n log n) overall

#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;
int num;     // total number of components currently
int maxsize; // size of largest component, updated on every merge → O(1) per query

// dfs to mark all nodes of a connected component
// i       = current node
// parent  = the component id (root node that started this dfs)
// vis     = visited array
// compid  = stores which component each node belongs to
// sz      = stores size of each component
// nodes   = stores list of nodes belonging to each component id
void dfs(int i,vector<vector<int>> & adj,vector<int> & vis,vector<int> &compid,int parent,vector<int> &sz,vector<vector<int>>&nodes) {
	vis[i]=1;             // mark current node as visited
	compid[i]=parent;     // this node belongs to component 'parent'
	nodes[parent].push_back(i); // add this node to parent's node list
	sz[parent]++;         // increment size of this component
	for(int u: adj[i]) {
		if(!vis[u]) {
			dfs(u,adj,vis,compid,parent,sz,nodes); // visit unvisited neighbors with same parent
		}
	}
}

// runs dfs from every unvisited node to find all components
// used only for the first edge to build everything from scratch
// also updates maxsize after each component is fully explored
void  help(vector<vector<int>> &adj,vector<int> &compid,vector<int> &sz,vector<vector<int>>&nodes) {
	vector<int> vis(adj.size(),0);
	for(int i=1; i<(int)adj.size(); i++) {
		if(!vis[i]) {
			// each unvisited node starts a new component, using i as component id
			dfs(i,adj,vis,compid,i,sz,nodes);
			maxsize=max(maxsize,sz[i]); // after full component found, check if its the largest
		}
	}
	return ;
}

// called for every edge after the first one
// merges the two components that a and b belong to
// updates maxsize right after merge in O(1), no scanning needed
void secondhelp(int a,int b, vector<vector<int>> &adj,vector<int> &compid,vector<int> &sz,vector<vector<int>>&nodes) {
	int aid=compid[a]; // component id of a
	int bid=compid[b]; // component id of b
	if(aid==bid) return ; // already in same component, nothing to do

	if(sz[aid]>=sz[bid]) {
		// component of a is bigger, so move all nodes of b's component into a's
		for(int i:nodes[bid]) {
			compid[i]=aid;           // update each node's component id to aid
			nodes[aid].push_back(i); // add node to aid's node list
		}
		nodes[bid].clear();  // bid's list is now empty
		sz[aid]+=sz[bid];    // aid's size grows by bid's size
		sz[bid]=0;           // bid's size is now 0
		num--;               // one less component
		maxsize=max(maxsize,sz[aid]); // only the merged component can be the new largest
	}
	else {
		// component of b is bigger, so move all nodes of a's component into b's
		for(int i:nodes[aid]) {
			compid[i]=bid;           // update each node's component id to bid
			nodes[bid].push_back(i); // add node to bid's node list
		}
		nodes[aid].clear();  // aid's list is now empty
		sz[bid]+=sz[aid];    // bid's size grows by aid's size
		sz[aid]=0;           // aid's size is now 0
		num--;               // one less component
		maxsize=max(maxsize,sz[bid]); // only the merged component can be the new largest
	}
	return ;
}

void call(int n,int m) {
	vector<vector<int>> adj(n+1);
	vector<int> compid(n+1);        // component id of each node
	vector<int> sz(n+1, 0);        // size of each component
	vector<vector<int>> nodes(n+1); // nodes belonging to each component id
	num=n; // initially every node is its own component

	// initialise compid[i] = i, meaning node i is its own component
	for(int i=0; i<(int)compid.size(); i++) {
		compid[i]=i;
	}

	maxsize=0; // will be built up during help() for first edge

	// clear nodes and sizes before starting
	for(int i=1; i<=n; i++) {
		nodes[i].clear();
		sz[i] = 0;
	}

	// handle first edge separately: add it to adj and run full dfs to set up components
	// maxsize gets updated inside help(), no separate scan needed
	for(int i=0; i<1; i++) {
		int a,b;
		cin>>a>>b;
		adj[a].push_back(b);
		adj[b].push_back(a);
		help(adj,compid,sz,nodes); // build all components from scratch via dfs
		num--;                     // one edge added means one less component
		cout<<num<<" "<<maxsize<<endl;
	}

	// handle all remaining edges using merge logic
	// maxsize gets updated inside secondhelp(), no separate scan needed
	for(int i=1; i<m; i++) {
		int a,b;
		cin>>a>>b;
		secondhelp(a,b,adj,compid,sz,nodes); // merge components of a and b
		cout<<num<<" "<<maxsize<<endl;
	}
	return ;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	int n, m;
	cin >> n >> m;
	call(n, m);
	return 0;
}