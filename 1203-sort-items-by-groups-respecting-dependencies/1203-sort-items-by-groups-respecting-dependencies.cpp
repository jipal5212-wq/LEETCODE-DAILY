class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }
        vector<vector<int>> itemGraph(n), groupGraph(m);
        vector<int> itemIndegree(n, 0), groupIndegree(m, 0);
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;
                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }
        auto topoSort = [](vector<vector<int>>& graph, vector<int>& indegree) {
            vector<int> order;
            queue<int> q;
            for (int i = 0; i < indegree.size(); i++) {
                if (indegree[i] == 0)
                    q.push(i);
            }
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                order.push_back(u);
                for (int v : graph[u]) {
                    if (--indegree[v] == 0)
                        q.push(v);
                }
            }
            if (order.size() != graph.size())
                return vector<int>();
            return order;
        };
        vector<int> groupOrder = topoSort(groupGraph, groupIndegree);
        vector<int> itemOrder = topoSort(itemGraph, itemIndegree);
        if (groupOrder.empty() || itemOrder.empty())
            return {};
        vector<vector<int>> groupedItems(m);
        for (int item : itemOrder)
            groupedItems[group[item]].push_back(item);
        vector<int> ans;
        for (int g : groupOrder) {
            for (int item : groupedItems[g])
                ans.push_back(item);
        }
        return ans;
    }
};
