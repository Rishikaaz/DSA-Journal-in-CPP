class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> inDeg, outDeg;
        adj.reserve(pairs.size());
        inDeg.reserve(pairs.size());
        outDeg.reserve(pairs.size());

        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            outDeg[u]++;
            inDeg[v]++;
        }

        int start = pairs[0][0];
        for (const auto& [node, deg] : outDeg) {
            if (deg - inDeg[node] == 1) {
                start = node;
                break;
            }
        }

        vector<int> st = {start};
        vector<int> path;
        path.reserve(pairs.size() + 1);

        while (!st.empty()) {
            int u = st.back();
            auto& neighbors = adj[u];
            if (!neighbors.empty()) {
                int v = neighbors.back();
                neighbors.pop_back();
                st.push_back(v);
            } else {
                path.push_back(u);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        for (size_t i = 0; i + 1 < path.size(); i++) {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};