#include <iostream>
#include<bits/stdc++.h>
using namespace std;
int dx[4]= {-1,1,0,0};
int dy[4]= {0,0,1,-1};
char dir[4]= {'U','D','R','L'};

void call(int n,int m) {
	pair<int,int> s,e;
	vector<vector<char>> A(n,vector<char> (m));
	for(int i=0; i<n; i++) {
		for(int j=0; j<m; j++) {
			cin>>A[i][j];
			if(A[i][j]=='A') s= {i,j};
			if(A[i][j]=='B') e= {i,j};
		}
	}
	vector<vector<bool>> vis(n,vector<bool> (m));
	vector<vector<pair<int,int>>> parent(n, vector<pair<int,int>>(m, {-1,-1}));
	vector<vector<char>> movedir(n, vector<char>(m, ' '));
	queue<pair<int,int>> q;
	vis[s.first][s.second]=true;
	q.push(s);
	bool found=false;
	while(!q.empty()) {
		auto it=q.front();
		int i=it.first;
		int j=it.second;
		q.pop();
		if(i==e.first && j==e.second){
		    found=true;
		    break;
		}
			for(int d=0; d<4; d++) {
				int x=i+dx[d];
				int y=j+dy[d];

				if (x >= 0 && y >= 0 && x < n && y < m   // in bounds
				        && !vis[x][y]                          // not visited
				        && A[x][y] != '#') { // not a wall
				    parent[x][y]={i,j};
                    movedir[x][y]=dir[d];
					vis[x][y] = true;   // mark visited
					q.push({x, y});     // push neighbor
				}
			}
	}
	if(!found) {
	    cout<<"NO"<<endl;
	    return ;
	}
	string path="";
	int cx=e.first;
	int cy=e.second;
	while(cx!=s.first || cy!=s.second){
	    path+=movedir[cx][cy];
	    auto p=parent[cx][cy];
	    cx=p.first;
	    cy=p.second;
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