class Solution {
    vector<int> parent, sz;
    int find(int x) {
        if (parent[x] == x)
            return x;
        return parent[x] = find(parent[x]);
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b)
            return;
        if (sz[a] < sz[b])
            swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
    }
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        parent.resize(n);
        sz.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);
        vector<bool> ans;

        for (auto& req : requests) {
            int u = find(req[0]);
            int v = find(req[1]);

            if (u == v) {
                ans.push_back(true);
                continue;
            }

            bool valid = true;
            for (auto& r : restrictions) {
                int a = find(r[0]);
                int b = find(r[1]);
                if ((a == u && b == v) || (a == v && b == u)) {
                    valid = false;
                    break;
                }
            }

            ans.push_back(valid);
            if (valid)
                unite(u, v);
        }
        return ans;
    }
};