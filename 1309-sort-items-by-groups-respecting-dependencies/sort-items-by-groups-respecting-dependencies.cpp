class Solution {
private:
    vector<int> topoSort(int numNodes, const vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        for (int i = 0; i < numNodes; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        order.reserve(numNodes);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (int v : adj[u]) {
                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (static_cast<int>(order.size()) != numNodes) {
            return {};
        }
        return order;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGroup = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = nextGroup++;
            }
        }
        int totalGroups = nextGroup;

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<unordered_set<int>> groupAdjSet(totalGroups);
        vector<int> groupIndegree(totalGroups, 0);

        for (int i = 0; i < n; i++) {
            int gi = group[i];
            for (int prev : beforeItems[i]) {
                itemAdj[prev].push_back(i);
                itemIndegree[i]++;

                int gp = group[prev];
                if (gp != gi && groupAdjSet[gp].insert(gi).second) {
                    groupIndegree[gi]++;
                }
            }
        }

        vector<int> groupOrder = topoSort(totalGroups,
            [&]() {
                vector<vector<int>> gAdj(totalGroups);
                for (int g = 0; g < totalGroups; g++) {
                    gAdj[g].assign(groupAdjSet[g].begin(), groupAdjSet[g].end());
                }
                return gAdj;
            }(),
            groupIndegree);
        if (groupOrder.empty()) return {};

        vector<int> itemOrder = topoSort(n, itemAdj, itemIndegree);
        if (itemOrder.empty()) return {};

        vector<vector<int>> groupedItems(totalGroups);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};