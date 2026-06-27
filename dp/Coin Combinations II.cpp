#include <bits/stdc++.h>
using namespace std;
 
//#define int long long
const int MOD = 1e9 + 7;
 
signed main() {
    int n, x;
    cin >> n >> x;
 
    vector<int>coins(n);
    for (int i = 0; i < n; i++) cin >> coins[i];
    sort(coins.begin(), coins.end());
    vector<vector<int>>v(n+1,vector<int>(x+1,0));
    v[n][0]=1;
    for(int i =n-1;i>=0;i--){
        for(int j=0;j<=x;j++){
            v[i][j]=v[i+1][j];
            if(coins[i]<=j){
                v[i][j]+= v[i][j-coins[i]];
                v[i][j]%=MOD;
            }
        }
    }
    cout << v[0][x];
    return 0;
}


// #include <bits/stdc++.h>
// using namespace std;
// #define int long long
// const int MOD= 1e9+7;
// vector<int> coins;
// vector<vector<int>> dp;

// int solve(int sum, int i) {
//     if (sum == 0) return 1;
//     if (sum < 0) return 0;
//     if (i == coins.size()) return 0;
//     if (dp[sum][i] != -1) return dp[sum][i];

    
//     return dp[sum][i] =
//     (solve(sum, i + 1) + solve(sum - coins[i], i)) % MOD;
// }

// signed main() {
//     int n, x;
//     cin >> n >> x;

//     coins.resize(n);
//     for (int i = 0; i < n; i++) cin >> coins[i];
//     sort(coins.begin(),coins.end());

//     dp.resize(x + 1,vector<int>(n+1,-1));

//     int ans = solve(x,0);

//     cout << ans;
// }
