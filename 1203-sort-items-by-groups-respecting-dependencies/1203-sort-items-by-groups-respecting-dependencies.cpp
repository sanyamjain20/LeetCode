class Solution {
public:
    vector<int> topo(vector<vector<int>>& adj, vector<int>& indegree) {
        int n = adj.size();
        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        vector<int> order;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            order.push_back(u);

            for (int v : adj[u]) {
                if (--indegree[v] == 0)
                    q.push(v);
            }
        }

        if (order.size() != n)
            return {};

        return order;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Give every ungrouped item its own group
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(m);
        vector<int> groupIndegree(m, 0);

        for (int i = 0; i < n; i++) {
            for (int x : beforeItems[i]) {

                // Item dependency
                itemAdj[x].push_back(i);
                itemIndegree[i]++;

                // Dependency between different groups
                if (group[x] != group[i]) {
                    groupAdj[group[x]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort of groups
        vector<int> groupOrder = topo(groupAdj, groupIndegree);

        if (groupOrder.empty())
            return {};

        // Topological sort of items
        vector<int> itemOrder = topo(itemAdj, itemIndegree);

        if (itemOrder.empty())
            return {};

        // Put items into their groups according to item topological order
        vector<vector<int>> itemsInGroup(m);

        for (int item : itemOrder)
            itemsInGroup[group[item]].push_back(item);

        // Output groups in topological order
        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : itemsInGroup[g])
                ans.push_back(item);
        }

        return ans;
    }
};