class Solution {
    /** 2097. Valid Arrangement of Pairs
     * https://leetcode.com/problems/valid-arrangement-of-pairs/
     */
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> deg;
        adj.reserve(pairs.size() + 1);
        deg.reserve(pairs.size() + 1);
        for (const vector<int>& pair: pairs) {
            adj[pair[0]].push_back(pair[1]);
            ++deg[pair[0]];
            --deg[pair[1]];
        }
        int start = pairs[0][0];
        for (const auto& [u, d]: deg) {
            if (1 == d) {
                start = u;
                break;
            }
        }
        pairs.clear();
        vector<int> st = {start};
        while (!st.empty()) {
            const int u = st.back();
            // vector<int>& vv = adj[u];
            auto it = adj.find(u);
            if (adj.end() == it || it->second.empty()) {
                st.pop_back();
                if (!st.empty()) pairs.push_back({st.back(), u});
                // break;
                // for (auto x: pairs) {cout << format("[{},{}],", x[0], x[1]);} cout << endl;
            } else {
                st.push_back(it->second.back());
                it->second.pop_back();
            }
        }
        reverse(pairs.begin(), pairs.end());
        return pairs;
    }
};

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        const int M = pairs.size();
        vector<int> vals;
        vals.reserve(2 * M);
        for (const auto& pair: pairs) {
            vals.push_back(pair[0]);
            vals.push_back(pair[1]);
        }
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        const int N = vals.size();
        auto getID = [&vals](const int v) -> int {
            return lower_bound(vals.begin(), vals.end(), v) - vals.begin();
        };
        vector<int> deg(N);
        vector<pair<int, int>> edges;
        edges.reserve(M);
        vector<int> head(N + 1);
        for (const auto& e: pairs) {
            const int u = getID(e[0]);
            const int v = getID(e[1]);
            edges.emplace_back(u, v);
            ++head[u + 1];
            ++deg[u]; --deg[v];
        }
        
        for (int i = 0; i < N; ++i) {
            head[i + 1] += head[i];
        }
        vector<int> to(M);
        vector<int> tail = head;
        for (const auto& [u, v]: edges) {
            to[tail[u]++] = v;
        }
        // for (auto [u, v]: edges) {cout << format("[{},{}],", u, v);} cout << endl;
        // for (auto x: head) {cout << x << ',';} cout << endl;
        // for (auto x: tail) {cout << x << ',';} cout << endl;
        // for (auto x: to) {cout << x << ',';} cout << endl;
        int start = edges[0].first;
        for (int i = 0; i < N; ++i) {
            if (1 == deg[i]) {
                start = i;
                break;
            }
        }
        pairs.clear();
        vector<int> st;
        // st.reserve(N);
        st.reserve(M + 1);
        st.push_back(start);
        while (!st.empty()) {
            const int u = st.back();
            if (tail[u] == head[u]) {
                st.pop_back();
                if (!st.empty()) pairs.push_back({vals[st.back()], vals[u]});
            } else {
                st.push_back(to[--tail[u]]);
            }
        }
        reverse(pairs.begin(), pairs.end());
        return pairs;
    }
};

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        const int M = pairs.size();
        const int M2 = M * 2;
        vector<uint64_t> items(M2);
        for (int e = 0, e2 = 0; e < M; ++e) {
            const auto& pair = pairs[e];
            items[e2] = (uint64_t(pair[0]) << 32) | uint32_t(e2);
            ++e2;
            items[e2] = (uint64_t(pair[1]) << 32) | uint32_t(e2);
            ++e2;
        }
        sort(items.begin(), items.end());
        vector<int> C(M2);
        vector<int> vals;
        vals.reserve(2 * M);
        // for (const auto& pair: pairs) {
        //     vals.push_back(pair[0]);
        //     vals.push_back(pair[1]);
        // }
        // sort(vals.begin(), vals.end());
        // vals.erase(unique(vals.begin(), vals.end()), vals.end());
        // const int N = vals.size();
        // auto getID = [&vals](const int v) -> int {
        //     return lower_bound(vals.begin(), vals.end(), v) - vals.begin();
        // };
        {
            const auto item = items[0];
            const int val = item >> 32;
            const int pos = uint32_t(item);
            vals.push_back(val);
            C[pos] = 0;
        }
        int N = 1;
        for (int e = 1; e < M2; ++e) {
            const auto item = items[e];
            const int val = item >> 32;
            const int pos = uint32_t(item);
            if (vals.back() != val) {
                vals.push_back(val);
                ++N;
            }
            C[pos] = N - 1;
        }
        vector<int> deg(N);
        // vector<pair<int, int>> edges;
        // edges.reserve(M);
        vector<int> head(N + 1);
        // for (const auto& e: pairs) {
        //     const int u = getID(e[0]);
        //     const int v = getID(e[1]);
        for (int e = 0, e2 = 0; e < M; ++e) {
            const int u = C[e2++];
            const int v = C[e2++];
            // edges.emplace_back(u, v);
            ++head[u + 1];
            ++deg[u]; --deg[v];
        }
        
        for (int i = 0; i < N; ++i) {
            head[i + 1] += head[i];
        }
        vector<int> to(M);
        vector<int> tail = head;
        // for (const auto& [u, v]: edges) {
        //     to[tail[u]++] = v;
        for (int e = 0; e < M; ++e) {
            to[tail[C[2 * e]]++] = C[2 * e + 1];
        }
        // for (auto [u, v]: edges) {cout << format("[{},{}],", u, v);} cout << endl;
        // for (auto x: head) {cout << x << ',';} cout << endl;
        // for (auto x: tail) {cout << x << ',';} cout << endl;
        // for (auto x: to) {cout << x << ',';} cout << endl;
        int start = C[0];
        for (int i = 0; i < N; ++i) {
            if (1 == deg[i]) {
                start = i;
                break;
            }
        }
        pairs.clear();
        vector<int> st;
        st.reserve(M + 1);
        st.push_back(start);
        while (!st.empty()) {
            const int u = st.back();
            if (tail[u] > head[u]) {
                st.push_back(to[--tail[u]]);
            } else {
                st.pop_back();
                if (!st.empty()) pairs.push_back({vals[st.back()], vals[u]});
            }
        }
        reverse(pairs.begin(), pairs.end());
        return pairs;
    }
};

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        const int M = pairs.size();
        const int M2 = M * 2;
        vector<uint64_t> items(M2);
        for (int e = 0, e2 = 0; e < M; ++e) {
            const auto& pair = pairs[e];
            items[e2] = (uint64_t(pair[0]) << 32) | uint32_t(e2);
            ++e2;
            items[e2] = (uint64_t(pair[1]) << 32) | uint32_t(e2);
            ++e2;
        }
        auto radix = [](vector<uint64_t>& items) {
            const int N = items.size();
            if (1024 > N) {
                sort(items.begin(), items.end());
                return;
            }
            vector<uint64_t> buf(N);
            vector<int> cnt(65536);
            for (auto item: items) ++cnt[(item >> 32) & 0xFFFF];
            exclusive_scan(cnt.begin(), cnt.end(), cnt.begin(), 0);
            for (auto item: items) buf[cnt[(item >> 32) & 0xFFFF]++] = item;
            ranges::fill(cnt, 0);
            for (auto item: buf) ++cnt[item >> 48];
            exclusive_scan(cnt.begin(), cnt.end(), cnt.begin(), 0);
            for (auto item: buf) items[cnt[item >> 48]++] = item;
        };
        radix(items);
        // sort(items.begin(), items.end());
        vector<int> C(M2);
        vector<int> vals;
        vals.reserve(2 * M);
        {
            const auto item = items[0];
            const int val = item >> 32;
            const int pos = uint32_t(item);
            vals.push_back(val);
            C[pos] = 0;
        }
        int N = 1;
        for (int e = 1; e < M2; ++e) {
            const auto item = items[e];
            const int val = item >> 32;
            const int pos = uint32_t(item);
            if (vals.back() != val) {
                vals.push_back(val);
                ++N;
            }
            C[pos] = N - 1;
        }
        vector<int> deg(N);
        vector<int> head(N + 1);
        for (int e = 0, e2 = 0; e < M; ++e) {
            const int u = C[e2++];
            const int v = C[e2++];
            ++head[u + 1];
            ++deg[u]; --deg[v];
        }
        
        for (int i = 0; i < N; ++i) {
            head[i + 1] += head[i];
        }
        vector<int> to(M);
        vector<int> tail = head;
        for (int e = 0; e < M; ++e) {
            to[tail[C[2 * e]]++] = C[2 * e + 1];
        }
        // for (auto [u, v]: edges) {cout << format("[{},{}],", u, v);} cout << endl;
        // for (auto x: head) {cout << x << ',';} cout << endl;
        // for (auto x: tail) {cout << x << ',';} cout << endl;
        // for (auto x: to) {cout << x << ',';} cout << endl;
        int start = C[0];
        for (int i = 0; i < N; ++i) {
            if (1 == deg[i]) {
                start = i;
                break;
            }
        }
        pairs.clear();
        vector<int> st;
        st.reserve(M + 1);
        st.push_back(start);
        while (!st.empty()) {
            const int u = st.back();
            if (tail[u] > head[u]) {
                st.push_back(to[--tail[u]]);
            } else {
                st.pop_back();
                if (!st.empty()) pairs.push_back({vals[st.back()], vals[u]});
            }
        }
        reverse(pairs.begin(), pairs.end());
        return pairs;
    }
};

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        const int M = pairs.size();
        const int M2 = M * 2;
        vector<uint64_t> items(M2);
        for (int e = 0, e2 = 0; e < M; ++e) {
            const auto& pair = pairs[e];
            items[e2] = (uint64_t(pair[0]) << 32) | uint32_t(e2);
            ++e2;
            items[e2] = (uint64_t(pair[1]) << 32) | uint32_t(e2);
            ++e2;
        }
        auto radix = [](vector<uint64_t>& items) {
            const int N = items.size();
            if (1024 > N) {
                sort(items.begin(), items.end());
                return;
            }
            vector<uint64_t> buf(N);
            vector<int> cnt(65536);
            for (auto item: items) ++cnt[(item >> 32) & 0xFFFF];
            exclusive_scan(cnt.begin(), cnt.end(), cnt.begin(), 0);
            for (auto item: items) buf[cnt[(item >> 32) & 0xFFFF]++] = item;
            ranges::fill(cnt, 0);
            for (auto item: buf) ++cnt[item >> 48];
            exclusive_scan(cnt.begin(), cnt.end(), cnt.begin(), 0);
            for (auto item: buf) items[cnt[item >> 48]++] = item;
        };
        radix(items);
        // sort(items.begin(), items.end());
        vector<int> C(M2);
        // vector<int> vals;
        // vals.reserve(2 * M);
        {
            const auto item = items[0];
            // const int val = item >> 32;
            // const int pos = uint32_t(item);
            // vals.push_back(val);
            // C[pos] = 0;
            C[uint32_t(item)] = 0;
            items[0] = item >> 32;
        }
        int N = 1;
        for (int e = 1; e < M2; ++e) {
            const auto item = items[e];
            const int val = item >> 32;
            const int pos = uint32_t(item);
            // if (vals.back() != val) {
            //     vals.push_back(val);
            //     ++N;
            // }
            if (items[N - 1] != uint64_t(val)) {
                items[N++] = val;
            }
            C[pos] = N - 1;
        }
        vector<int> deg(N);
        vector<int> head(N + 1);
        for (int e = 0, e2 = 0; e < M; ++e) {
            const int u = C[e2++];
            const int v = C[e2++];
            ++head[u + 1];
            ++deg[u]; --deg[v];
        }
        
        for (int i = 0; i < N; ++i) {
            head[i + 1] += head[i];
        }
        vector<int> to(M);
        vector<int> tail = head;
        for (int e = 0; e < M; ++e) {
            to[tail[C[2 * e]]++] = C[2 * e + 1];
        }
        // for (auto [u, v]: edges) {cout << format("[{},{}],", u, v);} cout << endl;
        // for (auto x: head) {cout << x << ',';} cout << endl;
        // for (auto x: tail) {cout << x << ',';} cout << endl;
        // for (auto x: to) {cout << x << ',';} cout << endl;
        int start = C[0];
        for (int i = 0; i < N; ++i) {
            if (1 == deg[i]) {
                start = i;
                break;
            }
        }
        pairs.clear();
        vector<int> st;
        st.reserve(M + 1);
        st.push_back(start);
        while (!st.empty()) {
            const int u = st.back();
            if (tail[u] > head[u]) {
                st.push_back(to[--tail[u]]);
            } else {
                st.pop_back();
                // if (!st.empty()) pairs.push_back({vals[st.back()], vals[u]});
                if (!st.empty()) pairs.push_back({int(items[st.back()]), int(items[u])});
            }
        }
        reverse(pairs.begin(), pairs.end());
        return pairs;
    }
};

// [[17,18],[18,10],[10,18]]
// [[5,13],[10,6],[11,3],[15,19],[16,19],[1,10],[19,11],[4,16],[19,9],[5,11],[5,6],[13,5],[13,9],[9,15],[11,16],[6,9],[9,13],[3,1],[16,5],[6,5]]