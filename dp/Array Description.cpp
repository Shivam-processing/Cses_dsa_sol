#include <bits/stdc++.h>
using namespace std;
 
//#define int long long
const int MOD = 1e9 + 7;
int dp[100001][101];
int solve(int i,int prev,vector<int> &v,int m){
    
    if(i==v.size()) return 1;
    if( prev !=-1 && dp[i][prev]!=-1) return dp[i][prev];
    
    if(v[i]!=0) {
        if(prev==-1) return dp[i][prev]= solve(i+1, v[i],v,m);
        if(abs(prev-v[i])<=1) return dp[i][prev]= solve(i+1, v[i],v,m);
        else return dp[i][prev]=  0;
    }
    if(prev!=-1){
        int cur=0;
        if(1<=prev+1 && prev+1<=m) cur=(cur + solve(i+1,prev+1,v,m))%MOD;
        if(1<=prev &&prev<=m)   cur= (cur+ solve(i+1,prev,v,m))%MOD;
        if(prev>=2 && prev<=m)   cur = (cur+solve(i+1,prev-1,v,m))%MOD;
        return dp[i][prev]=cur;
    }
    else {
        int cur=0;
        for(int j =1;j<=m;j++){
            cur= (cur +solve(i+1,j,v,m))%MOD;
        }
        return dp[i][prev]= cur;
    }
    cout<<"p4 "<<endl;
    return dp[i][prev]=0;
    
}    


signed main() {
    int n,m;
    cin >> n >>m ;
    memset(dp,-1,sizeof(dp));
    vector<int> A(n);
    for(int i =0;i<n;i++) cin>> A[i];
    cout << solve(0,-1,A,m);
    return 0;
}

