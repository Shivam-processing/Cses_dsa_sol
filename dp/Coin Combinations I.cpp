#include <bits/stdc++.h>
using namespace std;
const int MOD= 1e9+7;
vector<int> coins;
vector<int> dp;

int solve(int sum) {
    if (sum == 0) return 1;
    if (sum < 0) return 0;

    if (dp[sum] != -1) return dp[sum];

    int ans = 0;

    for (int c : coins) {
        ans =( ans+ solve(sum - c))%MOD;
    }

    return dp[sum] = ans;
}

int main() {
    int n, x;
    cin >> n >> x;

    coins.resize(n);
    for (int i = 0; i < n; i++) cin >> coins[i];

    dp.assign(x + 1, -1);

    int ans = solve(x);

    cout << ans;
}