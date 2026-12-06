class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> deg;
        
        for (const auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            deg[p[0]]++;
            deg[p[1]]--;
        }
        
        int start = pairs[0][0];
        for (const auto& [node, diff] : deg) {
            if (diff == 1) {
                start = node;
                break;
            }
        }
        
        vector<int> path;
        auto dfs = [&](auto& self, int u) -> void {
            while (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                self(self, v);
            }
            path.push_back(u);
        };
        
        dfs(dfs, start);
        reverse(path.begin(), path.end());
        
        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        for (int i = 0; i + 1 < path.size(); ++i) {
            ans.push_back({path[i], path[i + 1]});
        }
        
        return ans;
    }
};