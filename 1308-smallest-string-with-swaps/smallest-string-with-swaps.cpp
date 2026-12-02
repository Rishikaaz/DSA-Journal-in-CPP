class Solution {
private:
    vector<int> parent;
    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b) parent[b] = a;
    }
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n= static_cast<int>(s.size());
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;
        for (const auto& p : pairs) {
            unite(p[0], p[1]);
        }
        unordered_map<int, vector<int>> groups;
        groups.reserve(n);
        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        for (auto& [_, idxs] : groups) {
            string chars;
            chars.reserve(idxs.size());
            for (int idx : idxs) {
                chars.push_back(s[idx]);
            }
            sort(chars.begin(), chars.end());
            for (size_t k = 0; k < idxs.size(); k++) {
                s[idxs[k]] = chars[k];
            }
        }

        return s;
    }
};