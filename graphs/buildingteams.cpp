#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;
using pii = pair<int,int>;
using ll=long long ;
int mod=1e9+7;

void bfscolorassign(vector<vector<int>> &adj,vector<int> & color,int i, int n,bool &flag){
    queue<pii> q;
    vector<int> vis(n+1,0);
    
    q.push({i,1});
    color[i]=1;
    while(!q.empty()){
        auto [pupil,col]=q.front();q.pop();
        vis[pupil]=1;
        for(int u: adj[pupil]){
            if(!vis[u]){
                if(col==1){
                    q.push({u,2});
                    color[u]=2;
                }
                else {
                    q.push({u,1});
                    color[u]=1;
                }
            }
            else {
                if(col==color[u]){
                    flag=true;
                    return ;
                }
            }
        }
    }
}

void call(int n, int m) {
	vector<vector<int>>adj(n+1);

	for (int i = 0; i < m; i++) {
		long long a, b;
		cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}

	vector<int> color(n+1,0);
	bool flag=0;
	for(int i=1;i<=n;i++){
	    if(color[i]==0){
	        bfscolorassign(adj,color,i,n,flag);
	        if(flag) {
	            cout<<"IMPOSSIBLE"<<endl;
	            return ;
	        }
	    }
	}
	for(int i=1;i<=n;i++){
	    cout<<color[i]<<" ";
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