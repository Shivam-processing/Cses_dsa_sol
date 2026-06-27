#include <bits/stdc++.h>
using namespace std;
 
//#define int long long
//const int MOD = 1e9 + 7;
int dp[1000001];
int solve(int n){
    if(n==0) return 0;
    if(dp[n]!=-1) return dp[n];
    string s=to_string(n);
    int ans=INT_MAX;
    for( char c: s){
        int k=c-'0';
        if(k!=0){
            ans=min(ans,solve(n-k));
        }
    }
    return dp[n]=ans+1;
}
 
signed main() {
    int n;
    cin >> n ;
    memset(dp,-1,sizeof(dp));
    cout << solve(n);
    return 0;
}

