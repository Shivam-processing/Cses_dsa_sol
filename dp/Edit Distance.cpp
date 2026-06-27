#include <bits/stdc++.h>
using namespace std;
 
//#define int long long
const int MOD = 1e9 + 7;
int dp[5001][5001];
int solve(int i,int j,string &s1,string &s2){
    if(j==s2.size()){
        return s1.size()-i;// deleting rest of s1
    }
    if(i==s1.size()) return s2.size()-j;// adding rest of s2
    if(dp[i][j]!=-1) return dp[i][j];
    if(s1[i]==s2[j]) return dp[i][j]= solve(i+1, j+1, s1,s2);
    
    //replace
    int first=solve(i+1,j+1,s1,s2);
    //delete
    int second=solve(i+1,j,s1,s2);
    // add
    int third=solve(i,j+1,s1,s2);
    
    return dp[i][j]= 1+ min({first,second,third});
}    


signed main() {
    string s1,s2;
    cin>>s1>>s2;
    memset(dp,-1,sizeof(dp));
    cout<<solve(0,0,s1,s2);
    return 0;
}


