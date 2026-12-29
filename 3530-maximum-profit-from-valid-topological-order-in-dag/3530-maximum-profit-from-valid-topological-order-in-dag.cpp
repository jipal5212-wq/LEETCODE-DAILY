class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n, 0);
        for (auto& e : edges) {
            pre[e[1]] |= (1 << e[0]);
        }
        int m = 1 << n;
        vector<int> dp(m, -1);
        dp[0] = 0;
        for (int mask = 0; mask < m; mask++) {
            if (dp[mask] == -1)
                continue;
            int pos = __builtin_popcount(mask) + 1;
            for (int i = 0; i < n; i++) {
                if (mask & (1 << i))
                    continue;
                if ((mask & pre[i]) == pre[i]) {
                    int next = mask | (1 << i);
                    dp[next] = max(dp[next], dp[mask] + score[i] * pos);
                }
            }
        }
        return dp[m - 1];
    }
};
