class Solution {
    /** 71. Simplify Path
     * https://leetcode.com/problems/simplify-path/
     */
public:
    string simplifyPath(string& path) {
        vector<string_view> st;
        string_view sv(path);
        const int N = path.length();
        for (int i = 1; i < N; ++i) {
            while (i < N && '/' == path[i]) ++i;
            const int b = i;
            while (i < N && '/' != path[i]) ++i;
            const string_view df = sv.substr(b, i - b);
            if (df.empty() || "." == df) continue;
            if (".." == df) {
                if (!st.empty()) st.pop_back();
            } else st.push_back(df);
        }
        if (st.empty()) return "/";
        int L = 0;
        // char* p = path.data();
        for (const auto& s: st) {
            path[L++] = '/';
            for (const char c: s) path[L++] = c;
            // const int l = s.size();
            // memmove(p + L, s.data(), l);
            // L += l;
        }
        path.resize(L);
        return path;
    }
};

class Solution {
public:
    string simplifyPath(string& path) {
        // vector<string_view> st;
        // string_view sv(path);
        int L = 0;
        const int N = path.length();
        for (int i = 1; i < N; ++i) {
            while (i < N && '/' == path[i]) ++i;
            const int b = i;
            while (i < N && '/' != path[i]) ++i;
            // const string_view df = sv.substr(b, i - b);
            const int l = i - b;
            // if (df.empty() || "." == df) continue;
            if (0 == l || (1 == l && '.' == path[b])) continue;
            if (2 == l && '.' == path[b] && '.' == path[b + 1]) {
                while (0 < L && '/' != path[--L]);
            } else {
                path[L++] = '/';
                for (int j = b; j < i; ++j) path[L++] = path[j];
            }
            // if (".." == df) {
            //     if (!st.empty()) st.pop_back();
            // } else st.push_back(df);
        }
        if (0 == L) return "/";
        // if (st.empty()) return "/";
        // int L = 0;
        // // char* p = path.data();
        // for (const auto& s: st) {
        //     path[L++] = '/';
        //     for (const char c: s) path[L++] = c;
        //     // const int l = s.size();
        //     // memmove(p + L, s.data(), l);
        //     // L += l;
        // }
        path.resize(L);
        return path;
    }
};

class Solution {
public:
    string simplifyPath(string& path) {
        int L = 0;
        char* p = path.data();
        const int N = path.length();
        for (int i = 1; i < N; ++i) {
            while (i < N && '/' == p[i]) ++i;
            const int b = i;
            while (i < N && '/' != p[i]) ++i;
            const int l = i - b;
            if (0 == l || (1 == l && '.' == p[b])) continue;
            if (2 == l && '.' == p[b] && '.' == p[b + 1]) {
                while (0 < L && '/' != p[--L]);
            } else {
                p[L++] = '/';
                for (int j = b; j < i; ++j) p[L++] = p[j];
            }
        }
        if (0 == L) return "/";
        path.resize(L);
        return path;
    }
};