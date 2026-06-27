#include <bits/stdc++.h>
using namespace std;

//#define int long long
const int MOD = 1e9 + 7;
int target=0;
int dp[501][62626];//max target is 62625
int solve(int i,int sum, int n ) {
    if(sum>target) return 0;
    
    if(sum==target) return 1;
    
    if(i==n+1) return 0;
    
    if(dp[i][sum]!=-1) return dp[i][sum];
    
    return dp[i][sum]=(solve(i+1,sum+i,n) + solve(i+1,sum,n))%MOD;
}


signed main() {
	int n;
	cin>>n;
	int mx=(n)*(n+1)/2;
	if(mx%2!=0) {
	    cout<<0;
	    return 0 ;
	}
	target=mx/2;
	memset(dp,-1,sizeof(dp));
   cout<<solve(1,n,n-1);//initally chooseing the last element already so that it will not repeat solutoon for expample with n=4, total sum is 10 and we need 5, with normal recursion we  get 2 out puts as we will reach target sum 2 time , 14 and 23 though boht are same asfor 14, corresponding set is 23 only, there for as 4 ek na ek set m to include hona hi h , toh hum bas usi set ko coiunt kare, cuz we will never find 2,3 state here

}

// 1 2 3 4 5 
// 1 4 

