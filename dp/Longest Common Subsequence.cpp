#include <bits/stdc++.h>
using namespace std;
 
//#define int long long
const int MOD = 1e9 + 7;
int dp[1001][1001];
int solve(int i,int j,vector<int> &a,vector<int> &b){
    if(i==a.size() || j==b.size()) return 0;
    if(dp[i][j]!=-1) return dp[i][j];
    if(a[i]==b[j]) {
        return dp[i][j]= 1+solve(i+1, j+1, a,b);
    }
    
    int first=solve(i+1,j,a,b);
    
    int second=solve(i,j+1,a,b);
    
    return dp[i][j]= max(first,second);
}    


signed main() {
    int n,m;
    cin>>n>>m;
    vector<int> a(n);
    vector<int> b(m);
    for(int i =0;i<n;i++) cin>>a[i];
    for(int i =0;i<m;i++) cin>>b[i];
    memset(dp,-1,sizeof(dp));
    cout<<solve(0,0,a,b)<<endl;
    //for(int i : ans) cout<<i<<" ";
    // for(int i =0;i<n;i++){
    //     for(int j=0;j<m;j++){
    //         cout<<dp[i][j]<<" ";
    //     }
    //     cout<<endl;
    // }
    vector<int> ans;
    int i =0;int j=0;
    while(i<n && j<m){
        if(a[i]==b[j]){
            ans.push_back(a[i]);
            i++;
            j++;
        }
        else if(dp[i+1][j]>dp[i][j+1]) i++;
        else j++;
    }
    for(int i : ans) cout<<i<<" ";
    return 0;
}

// 3 3 3 2 2 -1 
// 3 3 3 2 2 1 
// 2 2 2 2 2 1 
// 2 2 2 2 -1 1 
// 1 1 1 1 1 1 
// 1 1 1 1 1 1 
// 1 1 1 1 0 0 
// 1 1 1 1 0 0 
// 1 3 
// 00 
// 10
// 11 
// 12
// 23
// 24
// 35
// 45
