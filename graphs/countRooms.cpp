#include <iostream>
#include<bits/stdc++.h>
using namespace std;
int dx[4]= {-1,1,0,0};
int dy[4]= {0,0,1,-1};
void dfs(int i, int j,vector<vector<char>> &A,vector<vector<bool>> &vis) {
	vis[i][j]=true;
	for(int d = 0; d < 4; d++) {
		int x = i + dx[d];
		int y = j + dy[d];
		if(x>=0 && y>=0 && x<A.size() && y<A[0].size()) {
			if(!vis[x][y] && A[x][y]=='.') {
				dfs(x,y,A,vis);
			}
		}
	}
}

int count(vector<vector<char>> &A) {
	vector<vector<bool>> vis(A.size(),vector<bool>(A[0].size(),false));
	int ans=0;
	for(int i=0; i<A.size(); i++) {
		for(int j=0; j<A[0].size(); j++) {
			if(!vis[i][j] && A[i][j]=='.') {
				ans++;
				dfs(i,j,A,vis);
			}
		}
	}

	return ans;
}
int main()
{
    ios::sync_with_stdio(false); cin.tie(NULL);
	int n,m;
	cin>>n>>m;
	vector<vector<char>> A(n,vector<char> (m));
	for(int i=0;i<n;i++){
	    for(int j=0;j<m;j++){
	        cin>>A[i][j];
	    }
	}
	cout<<count(A)<<endl;

	return 0;
}