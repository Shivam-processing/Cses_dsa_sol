// #include <bits/stdc++.h>
// using namespace std;
 
// //#define int long long
// const int MOD = 1e9 + 7;
// //int dp[501][501];
// int solve(int a,int b){
//     //cout<<a<<" "<<b<<endl;
//     if(a==b) return 0;
//     if(a%b==0) return (a/b )-1;
//     if(b%a==0) return (b/a )-1;
//     if(a>b) swap(a,b);
//     return 1 + solve(a,b-a);
// }    


// signed main() {
//     int n,m;
//     cin>>n>>m;
//     // vector<int> a(n);
//     // vector<int> b(m);
//     // for(int i =0;i<n;i++) cin>>a[i];
//     // for(int i =0;i<m;i++) cin>>b[i];
//     // memset(dp,-1,sizeof(dp));
//     cout<<solve(n,m);
    
// }

#include <bits/stdc++.h>
using namespace std;

//#define int long long
const int MOD = 1e9 + 7;
int dp[501][501];
int solve(int a,int b) {
	if(a==b) return 0;
    if(dp[a][b]!=-1) return dp[a][b];
	int ans = INT_MAX;

	for(int k = 1; k < a; k++)
		ans = min(ans,  solve(k,b) + solve(a-k,b));

	for(int k = 1; k < b; k++)
		ans = min(ans, solve(a,k) + solve(a,b-k));
	return dp[a][b]=1 +ans;
}


signed main() {
	int n,m;
	cin>>n>>m;
	// vector<int> a(n);
	// vector<int> b(m);
	// for(int i =0;i<n;i++) cin>>a[i];
	// for(int i =0;i<m;i++) cin>>b[i];
	memset(dp,-1,sizeof(dp));
	cout<<solve(n,m);

}

