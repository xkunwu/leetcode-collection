class Solution {
    /** 502. IPO
     * https://leetcode.com/problems/ipo/
     */
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        int n = profits.size();
        vector<pair<int, int>> P;
        P.reserve(n);
        for (int i = 0; i < n; ++i) {
            P.emplace_back(max(0, capital[i] - w), profits[i]);
        }
        ranges::sort(P, greater<>());
        // ranges::make_heap(P, greater<>());
        long long gain = 0;
        vector<int> heap;
        heap.reserve(n);
        while (k--) {
            while (0 < n && P[n - 1].first <= gain) {
                heap.push_back(P[--n].second);
                ranges::push_heap(heap);
            }
            // while (!P.empty() && P.front().first <= gain) {
            //     // for (auto [c, p]: P) {cout << format("({},{}),", c, p);} cout << endl;
            //     ranges::pop_heap(P, greater<>());
            //     heap.push_back(P.back().second);
            //     P.pop_back();
            //     ranges::push_heap(heap);
            // }
            // for (auto x: heap) {cout << x << ',';} cout << endl;
            if (heap.empty()) break;
            ranges::pop_heap(heap);
            gain += heap.back();
            heap.pop_back();
        }
        return w + gain;
    }
};

class Solution {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        int n = profits.size();
        ranges::sort(views::zip(capital, profits), greater<>());
        long long res = w;
        vector<int> heap;
        heap.reserve(n);
        while (k--) {
            while (0 < n && capital[n - 1] <= res) {
                heap.push_back(profits[--n]);
                ranges::push_heap(heap);
            }
            // for (auto x: heap) {cout << x << ',';} cout << endl;
            if (heap.empty()) break;
            ranges::pop_heap(heap);
            res += heap.back();
            heap.pop_back();
        }
        return res;
    }
};

class Solution {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        int n = profits.size();
        vector<uint64_t> P(n);
        for (int i = 0; i < n; ++i) {
            P[i] = (uint64_t(capital[i]) << 32) | uint32_t(profits[i]);
        }
        ranges::sort(P, greater<>());
        // ranges::make_heap(P, greater<>());
        long long gain = w;
        vector<int> heap;
        heap.reserve(n);
        while (k--) {
            while (0 < n && (P[n - 1] >> 32) <= gain) {
                heap.push_back(uint32_t(P[--n]));
                ranges::push_heap(heap);
            }
            // while (!P.empty() && (P.front() >> 32) <= gain) {
            //     // for (auto [c, p]: P) {cout << format("({},{}),", c, p);} cout << endl;
            //     ranges::pop_heap(P, greater<>());
            //     heap.push_back(uint32_t(P.back()));
            //     P.pop_back();
            //     ranges::push_heap(heap);
            // }
            // for (auto x: heap) {cout << x << ',';} cout << endl;
            if (heap.empty()) break;
            ranges::pop_heap(heap);
            gain += heap.back();
            heap.pop_back();
        }
        return gain;
    }
};