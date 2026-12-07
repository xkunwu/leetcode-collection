class Solution {
    /** 1203. Sort Items by Groups Respecting Dependencies
     * https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/
     */
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        vector<vector<int>> adjG(m + n);
        vector<vector<int>> mem(m);
        vector<vector<int>> adjI(n);
        for (int i = 0; i < n; ++i) {
            int& gi = group[i];
            if (-1 == gi) gi += m + 1 + i;
            if (m > gi) mem[gi].push_back(i);
        }
        // for (auto x: group) {cout << x << ',';} cout << endl;
        for (int i = 0; i < n; ++i) {
            const int& gi = group[i];
            for (const int& b: beforeItems[i]) {
                const int& gb = group[b];
                if (gb == gi) {
                    adjI[b].push_back(i);
                } else {
                    adjG[gb].insert(gi);
                }
            }
        }
        vector<int> flagG(m + n);
        vector<int> flagI(n);
        vector<int> res;
        res.reserve(n);
        auto dfs = [&](this auto&& dfs, const int& u) -> bool {
            flagI[u] = 1;
            for (const int& v: adjI[u]) {
                if (1 == flagI[v]) return false;
                if (0 == flagI[v]) if (!dfs(v)) return false;
            }
            res.push_back(u);
            flagI[u] = -1;
            return true;
        };
        auto expG = [&](const int& gi) -> bool {
            if (m <= gi) {
                res.push_back(gi - m);
            } else {
                for (const int& u: mem[gi]) {
                    if (0 == flagI[u]) if (!dfs(u)) return false;
                }
            }
            return true;
        };
        auto dfsG = [&](this auto&& dfsG, const int& gi) -> bool {
            flagG[gi] = 1;
            for (const int& v: adjG[gi]) {
                if (1 == flagG[v]) return false;
                if (0 == flagG[v]) if (!dfsG(v)) return false;
            }
            if (!expG(gi)) return false;
            flagG[gi] = -1;
            return true;
        };
        for (const int& gi: group) {
            if (0 == flagG[gi]) if (!dfsG(gi)) return {};
        }
        reverse(res.begin(), res.end());
        return res;
    }
};

class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        auto topoSort = [](const vector<vector<int>>& adj, vector<int>& indegree, vector<int>& order) -> bool {
            order.reserve(indegree.size());
            for (int i = 0; i < indegree.size(); ++i) {
                if (indegree[i] == 0) order.push_back(i);
            }
            for (size_t head = 0; head < order.size(); ++head) {
                const int& u = order[head];
                for (const int& v: adj[u]) {
                    if (0 == --indegree[v]) order.push_back(v);
                }
            }
            if (order.size() != indegree.size()) {
                order.clear();
                return false;
            }
            return true;
        };
        int groupCnt = m;
        for (int i = 0; i < n; ++i) {
            int& gi = group[i];
            if (gi == -1) gi = groupCnt++;
        }
        vector<vector<int>> adjG(groupCnt);
        vector<int> indG(groupCnt);
        vector<vector<int>> adjI(n);
        vector<int> indI(n);
        for (int v = 0; v < n; ++v) {
            const int& gv = group[v];
            for (const int& u: beforeItems[v]) {
                adjI[u].push_back(v);
                ++indI[v];
                const int& gu = group[u];
                if (gu != gv) {
                    adjG[gu].push_back(gv);
                    ++indG[gv];
                }
            }
        }
        vector<int> orderI;
        vector<int> orderG;
        if (!topoSort(adjI, indI, orderI) || !topoSort(adjG, indG, orderG)) return {};
        vector<vector<int>> mem(groupCnt);
        for (const int& item: orderI) {
            mem[group[item]].push_back(item);
        }
        vector<int> res;
        res.reserve(n);
        for (const int& g: orderG) {
            res.insert(res.end(), mem[g].begin(), mem[g].end());
        }
        return res;
    }
};

// n = 5; m = 5; group = [2,0,-1,3,0]; beforeItems = [[2,1,3],[2,4],[],[],[]];
// n = 5; m = 3; group = [0,0,2,1,0]; beforeItems = [[3],[],[],[],[1,3,2]];