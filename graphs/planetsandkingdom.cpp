#include<bits/stdc++.h>
using namespace std;

void dfshelper(int i, vector<vector<int>>& adj, stack<int> &st,vector<int>& vis) {
    vis[i] = 1;
    for (int u : adj[i]){
        if (!vis[u]) dfshelper(u, adj,st, vis);}
        
    st.push(i);
}

void assignkindom(int i, vector<vector<int>>& adj, vector<int>& vis,vector<int>& ans,int count) {
    vis[i] = 1;
    ans[i]=count;
    for (int u : adj[i]){
        if (!vis[u]) assignkindom(u, adj, vis,ans,count);}
}
void kosaraju( vector<vector<int>> &adj, vector<vector<int>> &radj){
    stack<int> st;
    vector<int> vis(adj.size(),0);
    vector<int> rvis(adj.size(),0);
    for(int i=1;i<adj.size();i++){
        if(!vis[i]){
            dfshelper(i,adj,st,vis);
        }
    }
    int count=0;
    vector<int> ans(adj.size()+1,0);
    while(!st.empty()){
        int x=st.top(); st.pop();
        if(rvis[x]) continue;
        count++;
        assignkindom(x,radj,rvis,ans,count);
    }
    cout<<count<<endl;
    for(int i=1;i<adj.size();i++){
        cout<<ans[i]<<" ";
    }
    
}

void call(int n, int m) {
    vector<vector<int>> adj(n + 1), radj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        radj[b].push_back(a);   // reversed edge
    }

    kosaraju(adj,radj);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    call(n, m);
    return 0;
}