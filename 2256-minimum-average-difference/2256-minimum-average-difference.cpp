class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        long long total = 0;
        for (int x : nums)
            total += x;
        long long leftSum = 0;
        long long mini = LLONG_MAX;
        int ans = 0;
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            leftSum += nums[i];
            total -= nums[i];

            long long leftAvg = leftSum / (i + 1);
            long long rightAvg = (i == n - 1) ? 0 : total / (n - i - 1);

            long long diff = abs(leftAvg - rightAvg);

            if (diff < mini) {
                mini = diff;
                ans = i;
            }
        }

        return ans;
    }
};