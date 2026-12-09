class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(sub.size());
        if (m > n) return false;

        bool canReplace[256][256] = {};
        for (const auto& mp : mappings) {
            unsigned char oldCh = static_cast<unsigned char>(mp[0]);
            unsigned char newCh = static_cast<unsigned char>(mp[1]);
            canReplace[oldCh][newCh] = true;
        }

        for (int i = 0; i <= n - m; i++) {
            bool ok = true;
            for (int j = 0; j < m; j++) {
                unsigned char c = static_cast<unsigned char>(sub[j]);
                unsigned char t = static_cast<unsigned char>(s[i + j]);
                if (c != t && !canReplace[c][t]) {
                    ok = false;
                    break;
                }
            }
            if (ok) return true;
        }

        return false;
    }
};