class Solution {
    /** 210. Course Schedule II
     * https://leetcode.com/problems/course-schedule-ii/
     */
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> ideg(numCourses);
        for (const auto& e: prerequisites) {
            adj[e[1]].push_back(e[0]);
            ++ideg[e[0]];
        }
        // vector<int> cur;
        // for (int i = 0; i < numCourses; ++i) {
        //     if (0 == ideg[i]) cur.push_back(i);
        // }
        vector<int> res;
        res.reserve(numCourses);
        for (int i = 0; i < numCourses; ++i) {
            if (0 == ideg[i]) res.push_back(i);
        }
        // while (!cur.empty()) {
        //     vector<int> nxt;
        //     for (int u: cur) {
        //         res.push_back(u);
        //         for (int v: adj[u]) {
        //             if (0 == --ideg[v]) nxt.push_back(v);
        //         }
        //     }
        //     cur = move(nxt);
        // }
        for (size_t head = 0; head < res.size(); ++head) {
            const int u = res[head];
            for (int v: adj[u]) {
                if (0 == --ideg[v]) res.push_back(v);
            }
        }
        // return res;
        return (res.size() == numCourses) ? res : vector<int>{};
    }
};

class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        const int m = prerequisites.size();
        vector<int> head(numCourses + 1);
        vector<int> ideg(numCourses);
        for (const auto& e: prerequisites) {
            ++head[e[1] + 1];
            ++ideg[e[0]];
        }
        exclusive_scan(head.begin(), head.end(), head.begin(), 0);
        // for (auto x: head) {cout << x << ',';} cout << endl;
        vector<int> ev(m);
        for (const auto& e: prerequisites) {
            ev[head[e[1] + 1]++] = e[0];
        }
        // for (auto x: head) {cout << x << ',';} cout << endl;
        // for (auto x: ev) {cout << x << ',';} cout << endl;
        vector<int> res;
        res.reserve(numCourses);
        for (int i = 0; i < numCourses; ++i) {
            if (0 == ideg[i]) res.push_back(i);
        }
        for (size_t t = 0; t < res.size(); ++t) {
            const int u = res[t];
            const int r = head[u + 1];
            for (int j = head[u]; j < r; ++j) {
                int v = ev[j];
                if (0 == --ideg[v]) res.push_back(v);
            }
        }
        if (res.size() < numCourses) return {};
        return res;
    }
};