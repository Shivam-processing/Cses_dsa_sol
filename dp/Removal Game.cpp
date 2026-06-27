#include <bits/stdc++.h>
using namespace std;

//#define int long long
const int MOD = 1e9 + 7;
long long  solve(int i,int j , vector<int> &a,vector<vector<long long>> &dp) {
	//1421
	if(i==j) return a[i];
	if(j==i+1) {
	    return max(a[i],a[j]);
	}
	if(dp[i][j]!=-1) return dp[i][j];
	
	long long common = solve(i+1,j-1,a,dp);
	long long first=a[i]+min(solve(i+2,j,a,dp),common);
	long long second=a[j]+min(common,solve(i,j-2,a,dp));
	return dp[i][j]=max(first,second);
}


signed main() {
	int n;
	cin>>n;
	vector<int> a(n);
	vector<vector<long long>> dp(n+1,vector<long long>(n+1,0));
	
	for(int i=0; i<n; i++) {
	    cin>> a[i];
	    dp[i][i]=a[i];
	}
	
	for(int i=1; i<n; i++){
	    for(int r = 0; r<n-i; r++){
	        int c = r+i;
	        dp[r][c] = max(a[r]+min(dp[r+1][c-1], dp[r+2][c]), a[c]+min(dp[r+1][c-1], dp[r][c-2]));
	    }
	}
	
// 	for(int i=0; i<n; i++){
// 	    for(int r = 0; r<n; r++){
// 	        cout<<dp[i][r]<<" ";
// 	    }
// 	    cout<<endl;
// 	}
    cout<<dp[0][n-1];
}
// -5 5 -5 6 -8 -9 -6 3 0 2
// a= 2 3  5 
// b= 0 -5 

