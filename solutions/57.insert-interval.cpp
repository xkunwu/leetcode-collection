class Solution {
    /** 57. Insert Interval
     * https://leetcode.com/problems/insert-interval/
     */
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        const int n = intervals.size();
        int nb = newInterval[0];
        const auto itb = lower_bound(intervals.begin(), intervals.end(), nb, [](const auto& item, const int target) {
            return item[1] < target;
        });
        if (intervals.end() == itb) {
            intervals.push_back(newInterval);
            return intervals;
        }
        // cout << (*itb)[0] << ',' << (*itb)[1] << endl;
        int ne = newInterval[1];
        vector<vector<int>> res;
        if ((*itb)[0] > ne) {
            res.reserve(n + 1);
            res.insert(res.end(), make_move_iterator(intervals.begin()), make_move_iterator(itb));
            res.push_back(move(newInterval));
            res.insert(res.end(), make_move_iterator(itb), make_move_iterator(intervals.end()));
            return res;
        }
        if ((*itb)[0] < nb) nb = (*itb)[0];
        if ((*itb)[1] > ne) ne = (*itb)[1];
        // cout << nb << ',' << ne << endl;
        res.reserve(n);
        res.insert(res.end(), make_move_iterator(intervals.begin()), make_move_iterator(itb));
        // for (auto x: res) {cout << format("[{},{}],", x[0], x[1]);} cout << endl;
        auto it = itb + 1;
        for (; it != intervals.end() && ne >= (*it)[0]; ++it) {
            ne = max(ne, (*it)[1]);
        }
        res.push_back({nb, ne});
        res.insert(res.end(), make_move_iterator(it), make_move_iterator(intervals.end()));
        return res;
    }
};

class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        int nb = newInterval[0];
        int ne = newInterval[1];
        const auto itb = lower_bound(intervals.begin(), intervals.end(), nb, [](const auto& item, const int target) {
            return item[1] < target;
        });
        const auto ite = upper_bound(itb, intervals.end(), ne, [](const int target, const auto& item) {
            return target < item[0];
        });
        if (itb != ite) {
            nb = min(nb, (*itb)[0]);
            ne = max(ne, (*prev(ite))[1]);
        }
        // if (intervals.end() != itb && intervals.end() != ite) cout << format("[{},{}] [{},{}]\n", (*itb)[0], (*itb)[1], (*ite)[0], (*ite)[1]);
        // cout << nb << ',' << ne << endl;
        vector<vector<int>> res;
        res.reserve(intervals.size() - distance(itb, ite) + 1);
        res.insert(res.end(), make_move_iterator(intervals.begin()), make_move_iterator(itb));
        // for (auto x: res) {cout << format("[{},{}],", x[0], x[1]);} cout << endl;
        res.push_back({nb, ne});
        res.insert(res.end(), make_move_iterator(ite), make_move_iterator(intervals.end()));
        return res;
    }
};

class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        int nb = newInterval[0];
        int ne = newInterval[1];
        const auto itb = lower_bound(intervals.begin(), intervals.end(), nb, [](const auto& item, const int target) {
            return item[1] < target;
        });
        const auto ite = upper_bound(itb, intervals.end(), ne, [](const int target, const auto& item) {
            return target < item[0];
        });
        if (itb == ite) {
            intervals.insert(itb, move(newInterval));
        } else {
            (*itb)[0] = min(nb, (*itb)[0]);
            (*itb)[1] = max(ne, (*prev(ite))[1]);
            intervals.erase(next(itb), ite);
        }
        return intervals;
    }
};

class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        const int n = intervals.size();
        int nb = newInterval[0];
        int ne = newInterval[1];
        vector<vector<int>> res;
        res.reserve(n + 1);
        int i = 0;
        for (; i < n && intervals[i][1] < nb; ++i) res.push_back(move(intervals[i]));
        for (; i < n && intervals[i][0] <= ne; ++i) {
            nb = min(nb, intervals[i][0]);
            ne = max(ne, intervals[i][1]);
        }
        res.push_back({nb, ne});
        for (; i < n; ++i) res.push_back(move(intervals[i]));
        return res;
    }
};

class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        const int n = intervals.size();
        int nb = newInterval[0];
        int ne = newInterval[1];
        // vector<vector<int>> res;
        // res.reserve(n + 1);
        int i = 0;
        // for (; i < n && intervals[i][1] < nb; ++i) res.push_back(move(intervals[i]));
        for (; i < n && intervals[i][1] < nb; ++i);
        if (i == n || intervals[i][0] > ne) {
            intervals.insert(intervals.begin() + i, move(newInterval));
            return intervals;
        }
        intervals[i][0] = min(intervals[i][0], nb);
        ne = max(ne, intervals[i][1]);
        int j = i + 1;
        for (; j < n && intervals[j][0] <= ne; ++j) {
            // nb = min(nb, intervals[i][0]);
            ne = max(ne, intervals[j][1]);
        }
        // res.push_back({nb, ne});
        intervals[i][1] = ne;
        // for (; i < n; ++i) res.push_back(move(intervals[i]));
        intervals.erase(intervals.begin() + i + 1, intervals.begin() + j);
        // return res;
        return intervals;
    }
};

// [] [5,7]