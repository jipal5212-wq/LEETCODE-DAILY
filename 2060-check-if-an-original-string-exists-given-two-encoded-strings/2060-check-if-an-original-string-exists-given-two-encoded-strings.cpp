class Solution {
public:
    map<tuple<int, int, int>, bool> dp;
    bool solve(int i, int j, int diff, string& s1, string& s2) {
        int n = s1.size(), m = s2.size();
        if (i == n && j == m) {
            return diff == 0;
        }
        auto key = make_tuple(i, j, diff);
        if (dp.count(key)) {
            return dp[key];
        }
        bool ans = false;
        if (i < n && isdigit(s1[i])) {
            int num = 0;
            for (int k = i; k < n && k < i + 3 && isdigit(s1[k]); k++) {
                num = num * 10 + (s1[k] - '0');
                if (solve(k + 1, j, diff + num, s1, s2)) {
                    return dp[key] = true;
                }
            }
        }
        if (j < m && isdigit(s2[j])) {
            int num = 0;
            for (int k = j; k < m && k < j + 3 && isdigit(s2[k]); k++) {
                num = num * 10 + (s2[k] - '0');
                if (solve(i, k + 1, diff - num, s1, s2)) {
                    return dp[key] = true;
                }
            }
        }
        if (diff > 0 && j < m && isalpha(s2[j])) {
            ans = solve(i, j + 1, diff - 1, s1, s2);
        } else if (diff < 0 && i < n && isalpha(s1[i])) {
            ans = solve(i + 1, j, diff + 1, s1, s2);
        } else if (diff == 0 && i < n && j < m && s1[i] == s2[j]) {
            ans = solve(i + 1, j + 1, 0, s1, s2);
        }
        return dp[key] = ans;
    }
    bool possiblyEquals(string s1, string s2) {
        dp.clear();
        return solve(0, 0, 0, s1, s2);
    }
};