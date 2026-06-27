#include <bits/stdc++.h>
using namespace std;
 
//#define int long long
const int MOD = 1e9 + 7;
int dp[1001][1001];
int solve(int i,int j ,vector<vector<char>>&v){
    if(i>=v.size() || j>=v.size()) return 0;//order or these if statements strictly need to be this
    if(v[i][j]=='*') return 0;// dest is trap there fore output must be 0;
    if(i==v.size()-1 && i==j) return 1;
    if(dp[i][j]!=-1) return dp[i][j];
    return dp[i][j]=(solve(i+1,j,v)+ solve(i,j+1,v))%MOD;
}
 
signed main() {
    int n;
    cin >> n ;
    memset(dp,-1,sizeof(dp));
    vector<vector<char>> v(n,vector<char>(n));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cin>> v[i][j];
        }
    }
    cout << solve(0,0,v);
    return 0;
}

