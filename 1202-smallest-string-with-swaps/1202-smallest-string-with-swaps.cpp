class Solution {
public:
    void dfs(int u, vector<vector<int>>& adj, vector<int>& vis,
             vector<int>& v) {
        vis[u] = 1;
        v.push_back(u);
        for (int x : adj[u]) {
            if (!vis[x])
                dfs(x, adj, vis, v);
        }
    }
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<vector<int>> adj(n);
        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            adj[p[1]].push_back(p[0]);
        }
        vector<int> vis(n, 0);
        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                vector<int> v;
                dfs(i, adj, vis, v);
                string temp = "";
                for (int x : v)
                    temp += s[x];
                sort(v.begin(), v.end());
                sort(temp.begin(), temp.end());
                for (int j = 0; j < v.size(); j++)
                    s[v[j]] = temp[j];
            }
        }
        return s;
    }
};
