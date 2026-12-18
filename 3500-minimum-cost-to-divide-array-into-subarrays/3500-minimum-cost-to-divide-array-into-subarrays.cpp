class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> pre1(n + 1, 0), pre2(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            pre1[i] = pre1[i - 1] + nums[i - 1];
            pre2[i] = pre2[i - 1] + cost[i - 1];
        }
        vector<long long> dp(n + 1, 1e18);
        dp[0] = 0;
        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {
                long long cur = pre1[i] * (pre2[i] - pre2[j]) +
                                1LL * k * (pre2[n] - pre2[j]);
                dp[i] = min(dp[i], dp[j] + cur);
            }
        }
        return dp[n];
    }
};
