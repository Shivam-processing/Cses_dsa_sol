#include <iostream>
#include<bits/stdc++.h>
using namespace std;
const long long MOD=1e9+7;
long long call(long long cur,int j,long long  n,vector<vector<int>> &dp){
    if(cur>n) return 0;
    if(cur==n) return 1;
    if(dp[cur][j]!=-1) return dp[cur][j];
    long long ans=0;
    for(int i=1;i<7;i++){
        ans+=call(cur+i,i,n,dp);
    }
    return dp[cur][j]=ans%MOD;
}
void solve(long long n){
    vector<vector<int>> dp(n,vector<int>(7,-1));
    long long  ans=0;
    for(int i=1;i<7;i++ ){
        long long cur=call(i,i,n,dp);
        //cout<<cur<<endl;
        ans= (ans+cur)%MOD;
    }
    cout<<ans;
    return ;
}

int main()
{
    long long n;
    cin>>n;
     solve(n);

    return 0;
}