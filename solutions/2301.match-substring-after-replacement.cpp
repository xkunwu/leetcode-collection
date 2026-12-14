class Solution {
    /** 2301. Match Substring After Replacement
     * https://leetcode.com/problems/match-substring-after-replacement/
     */
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        // unordered_map<char, unordered_set<char>> M;
        // for (const auto& vc: mappings) {
        //     M[vc[0]].insert(vc[1]);
        // }
        bool M[128][128] = {};
        for (const auto& vc : mappings) M[vc[0]][vc[1]] = true;
        // for (auto [a, b]: M) {cout << a << ':'; for (auto x: b) {cout << x << ',';} cout << endl;}
        const int n = s.size();
        const int len = sub.size();
        for (int b = n - len; b >= 0; --b) {
            // cout << s.substr(b, len) << ":";
            int j = 0;
            for (; j < len; ++j) {
                const char sj = s[b + j];
                const char tj = sub[j];
                if (sj == tj) continue;
                // const auto it = M.find(tj);
                // if (M.end() == it || !it->second.contains(sj)) break;
                if (sj != tj && !M[tj][sj]) break;
            }
            if (len == j) return true;
        }
        return false;
    }
};

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        // unordered_map<char, unordered_set<char>> M;
        // for (const auto& vc: mappings) {
        //     M[vc[0]].insert(vc[1]);
        // }
        // bool M[128][128] = {};
        // for (const auto& vc : mappings) M[vc[0]][vc[1]] = true;
        uint64_t M[128][2] = {};
        for (int j = 0; j < 128; ++j) M[j][j >> 6] = 1ULL << (j & 63);
        for (const auto& vc : mappings) {
            const uint8_t v0 = vc[0];
            const uint8_t v1 = vc[1];
            M[v0][v1 >> 6] |= 1ULL << (v1 & 63);
        }
        const int n = s.size();
        const int len = sub.size();
        for (int b = n - len; b >= 0; --b) {
            int j = 0;
            for (; j < len; ++j) {
                // const char sj = s[b + j];
                // const char tj = sub[j];
                // if (sj == tj) continue;
                // // const auto it = M.find(tj);
                // // if (M.end() == it || !it->second.contains(sj)) break;
                // if (sj != tj && !M[tj][sj]) break;
                const uint8_t sj = s[b + j];
                const uint8_t tj = sub[j];
                if (!((M[tj][sj >> 6] >> (sj & 63)) & 1ULL)) break;
            }
            if (len == j) return true;
        }
        return false;
    }
};

// "9314o85hn6gc0amwqxipx4lgqokxlobgbhkcp6oyamuols1f2w65il0mm4i28omxq2occg7trfm6sx7o5zkoq4po5uzmuet"
// "kcp6oyamuols1f2w65il0mm4i28omx"
// [["a","4"]]