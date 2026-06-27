#include <bits/stdc++.h>
using namespace std;

vector<int> coins;
vector<int> dp;

int solve(int sum) {
    if (sum == 0) return 0;
    if (sum < 0) return 1e9;

    if (dp[sum] != -1) return dp[sum];

    int ans = 1e9;

    for (int c : coins) {
        ans = min(ans, 1 + solve(sum - c));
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

    cout << (ans >= 1e9 ? -1 : ans);
}