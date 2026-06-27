
#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;
long long  primMST(vector<vector<pll>> & adj){
    int n=adj.size()-1;
    vector<long long > key(n+1,INT_MAX);
    vector<bool> inMST(n+1,false);
    
    priority_queue<pll,vector<pll>,greater<pll>> pq;
    pq.push({0,1});
    key[1]=0;
    long long  totalweight=0;
    int count=0;
    while(!pq.empty()){
        auto [wt,u]=pq.top();pq.pop();
        if(inMST[u]) continue;
        inMST[u]=true;
        totalweight+=wt;
        count++;
        for(auto [v,w]: adj[u]){
            if(!inMST[v] && key[v]>w){
                key[v]=w;
                pq.push({w,v});
            }
        }
    }
    if(count<n){
        return -1;
    }
    return totalweight ;
}

void call(int n,int m) {
	vector<vector<pll>> adj(n+1);
	for(int i=0; i<m; i++) {
	    int a,b,c;
		cin>>a>>b>>c;
		adj[a].push_back({b,c});
		adj[b].push_back({a,c});
	}
	
	long long ans=primMST(adj);
	if(ans==-1) cout<<"IMPOSSIBLE"<<endl;
	else cout<<ans<<endl;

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