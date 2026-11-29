class Solution {
    /** 207. Course Schedule
     * https://leetcode.com/problems/course-schedule/
     */
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> indegree(numCourses);
        for (const auto& e: prerequisites) {
            adj[e[1]].push_back(e[0]);
            ++indegree[e[0]];
        }
        vector<int> cur;
        for (int i = 0; i < numCourses; ++i) {
            if (0 == indegree[i]) cur.push_back(i);
        }
        int nn = 0;
        while (!cur.empty()) {
            // for (auto x: cur) { cout << x << ','; } cout << endl;
            // for (auto x: indegree) { cout << x << ','; } cout << endl;
            vector<int> nxt;
            for (const int& u: cur) {
                ++nn;
                for (const int& v: adj[u]) {
                    if (0 == --indegree[v]) nxt.push_back(v);
                }
            }
            cur = move(nxt);
        }
        return (nn == numCourses);
    }
};

class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        for (const auto& e: prerequisites) {
            adj[e[1]].push_back(e[0]);
        }
        vector<int> flag(numCourses);
        auto dfs = [&](this auto&& dfs, const int& u) -> bool {
            flag[u] = 1;
            // cout << u << ',';
            for (const int& v: adj[u]) {
                if (1 == flag[v]) return false;
                if (0 == flag[v]) if (!dfs(v)) return false;
            }
            flag[u] = -1;
            return true;
        };
        for (int u = 0; u < numCourses; ++u) {
            if (0 == flag[u]) if (!dfs(u)) return false;
            // cout << endl;
        }
        return true;
    }
};

// numCourses = 5; prerequisites = [[1,4],[2,4],[3,1],[3,2]];