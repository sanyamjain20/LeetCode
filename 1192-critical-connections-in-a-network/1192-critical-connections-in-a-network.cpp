class Solution {
public:
    void dfs(vector<vector<int>>& adj, int u,int par, vector<int>& low,
             vector<int>& disc, vector<bool>& s, int &timer,
             vector<vector<int>>& ans) {
        disc[u] = timer;
        low[u] = timer;
        timer++;
        s[u] = true;
        for (int v : adj[u]) {
            if(v==par)continue;
            if (disc[v] == -1) {
                dfs(adj, v,u, low, disc, s, timer, ans);
                low[u] = min(low[u], low[v]);

            } else if (s[v]) {
                low[u] = min(low[u], disc[v]);
            }
        }
        s[u] = false;
        for (int v : adj[u]) {
            if (low[v] > disc[u]) {
                ans.push_back({u, v});
            }
        }
    }
    vector<vector<int>> criticalConnections(int n,
                                            vector<vector<int>>& connections) {
        vector<vector<int>> adj(n);
        vector<vector<int>> ans;
        for (auto e : connections) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }
        vector<int> disc(n, -1);
        vector<int> low(n, -1);
        vector<bool> s(n,false);
        int timer = 0;
        for (int u = 0; u < n; u++) {
            if (disc[u] == -1) {
                dfs(adj, u,-1, low, disc, s, timer, ans);
            }
        }
        return ans;
    }
};