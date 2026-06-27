#include <iostream>
#include<bits/stdc++.h>
using namespace std;
int dx[4]= {-1,1,0,0};
int dy[4]= {0,0,1,-1};
char dir[4]= {'U','D','R','L'};
using pii=pair<int,int>;
void call(int n,int m) {
	vector<vector<char>> A(n,vector<char> (m));
	for(int i=0; i<n; i++) {
		for(int j=0; j<m; j++) {
			cin>>A[i][j];
		}
	}
	
	vector<vector<int>> monster_time(n,vector<int> (m,INT_MAX));
	vector<vector<bool>> vis(n, vector<bool>(m,false));
	vector<vector<char>> parent(n, vector<char>(m));
	queue<pii> q;
	for(int i=0;i<n;i++){
	    for(int j=0;j<m;j++){
	        if(A[i][j]=='M'){
	            q.push({i,j});
	            monster_time[i][j]=0;
	        }
	    }
	}
	//bfs from all monster simultaneously
	while(!q.empty()){
	    auto [x,y]=q.front();q.pop();
	    
	    for(int d=0;d<4;d++){
	        int nx=x+dx[d];
	        int ny=y+dy[d];
	        
	        if(nx>=0 && ny>=0 && nx<n && ny<m  &&
	           A[nx][ny]!='#' &&
	           monster_time[nx][ny]>monster_time[x][y]+1){
	               
	               monster_time[nx][ny]=monster_time[x][y]+1;
	               q.push({nx,ny});
	           }
	    }
	}
	
	pii start,exit_p={-1,-1};
	
	for(int i=0;i<n;i++){
	    for(int j=0;j<m;j++){
	        if(A[i][j]=='A'){
	            start={i,j};
	        }
	    }
	}
	
	q.push(start);
	vis[start.first][start.second]=true;
	vector<vector<int>>dist(n,vector<int>(m,0));
	
	bool escaped=false;
	while(!q.empty() && !escaped){
	    auto [x,y]=q.front();q.pop();
	    
	    if(x==0 ||y==0|| x==n-1 ||y==m-1){
	        exit_p={x,y};
	        escaped=true;
	        break;
	    }
	    
	    for(int d=0;d<4;d++){
	        int nx=x+dx[d];
	        int ny=y+dy[d];
	        
	        if(nx>=0 && ny>=0 && nx<n && ny<m  &&
	           A[nx][ny]!='#' &&
	           !vis[nx][ny] &&
	           dist[x][y]+1<monster_time[nx][ny]){
	               
	               vis[nx][ny]=true;
	               dist[nx][ny]=dist[x][y]+1;
	               parent[nx][ny]=dir[d];
	               q.push({nx,ny});
	           }
	    }
	}
	
	if(!escaped) {
	    cout<<"NO"<<endl;
	    return ;
	}
	string path="";
	pii cur=exit_p;
	while(cur!=start){
	    char curdir=parent[cur.first][cur.second];
	    path.push_back(curdir);
	    
	    int idx = find(dir, dir+4, curdir) - dir;
	    cur.first-=dx[idx];
	    cur.second-=dy[idx];
	}
	reverse(path.begin(), path.end());
	cout<<"YES"<<endl;
	cout<<path.size()<<endl;
	cout<<path<<endl;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    call(n, m);
    return 0;
}