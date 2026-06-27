#include <bits/stdc++.h>
using namespace std;

//#define int long long
const int MOD = 1e9 + 7;
set<int> s; 
void solve(int i,int sum , vector<int> &coins,vector<vector<bool>> &dp) {
	
	if(i==coins.size() ) {
	    s.insert(sum);
	    return ;
	}
	if(dp[i][sum]) return;
	dp[i][sum]=true;
	solve(i+1,sum,coins,dp);
	solve(i+1,sum+coins[i],coins,dp);
    
}


signed main() {
	int n;
	cin>>n;
	vector<int> a(n);
    int mx=0;
	for(int i=0; i<n; i++) {
	    cin>> a[i];
	    mx+=a[i];
	}
	vector<vector<bool>> dp(n,vector<bool>(mx+1,false));
    solve(0,0,a,dp);
    cout<<s.size()-1<<endl;//excluding 0 
    for(int i: s) {
        if(i!=0) cout<< i<<" ";}

}

