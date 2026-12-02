class Solution {
    struct DSU {
        vector<int> parent, sz;
        DSU(int n) : parent(n), sz(n, 1) {
            iota(parent.begin(), parent.end(), 0);
        }
        int find(int x) {
            return parent[x] == x ? x : parent[x] = find(parent[x]);
        }
        void unite(int a, int b) {
            a = find(a);
            b = find(b);
            if (a != b) {
                if (sz[a] < sz[b]) swap(a, b);
                parent[b] = a;
                sz[a] += sz[b];
            }
        }
    };

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        DSU dsu(n);

        for (const auto& p : pairs) {
            dsu.unite(p[0], p[1]);
        }

        vector<vector<int>> compIndices(n);
        vector<string> compChars(n);

        for (int i = 0; i < n; ++i) {
            int root = dsu.find(i);
            compIndices[root].push_back(i);
            compChars[root].push_back(s[i]);
        }

        for (int i = 0; i < n; ++i) {
            if (compIndices[i].empty()) continue;
            sort(compChars[i].begin(), compChars[i].end());
            for (int j = 0; j < (int)compIndices[i].size(); ++j) {
                s[compIndices[i][j]] = compChars[i][j];
            }
        }

        return s;
    }
};