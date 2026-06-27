#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
string solve(int i,int j,vector<vector<char>> &a,vector<vector<string> > &dp) {
	if(i==a.size() || j== a.size()) return "";
	if(i==a.size()-1 && i==j) return  string(1, a[i][j]);
	if(dp[i][j]!="") return dp[i][j];

	string r= solve(i,j+1,a,dp) ;
	string d=solve(i+1,j,a,dp) ;
	r=(r=="") ? "":a[i][j]+r;
	d=(d=="") ? "":a[i][j]+d;
	if(r=="") return dp[i][j]= d;
	if(d=="") return dp[i][j]=r;
	return dp[i][j]=min(r,d);
}


signed main() {
	int n;
	cin>>n;
	vector<vector<char>> a(n,vector<char>(n));

	for(int i=0; i<n; i++) {

		for(int j=0; j<n; j++) {

			cin>>a[i][j];

		}
	}
vector<vector<string>> dp(n, vector<string>(n, ""));
cout<<solve(0,0, a,dp);

}

