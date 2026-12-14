class Solution {
    /** 2086. Minimum Number of Food Buckets to Feed the Hamsters
     * https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/
     */
public:
    int minimumBuckets(string& hamsters) {
        if ("H" == hamsters) return -1;
        int food = -3, need = 0;
        int res = 0;
        for (const char h: hamsters) {
            if ('.' == h) {
                food = 0;
                if (1 == need) {
                    ++res;
                    --need;
                    food = 1;
                }
            } else {
                if (1 == food--) {
                    food = -3;
                    continue;
                }
                if (1 < ++need) {
                    if (-2 == food) {
                        ++res;
                        --need;
                        food = -3;
                    } else return -1;
                }
            }
            // cout << format("{} = {} : {} {}\n", h, res, food, need);
        }
        if (1 == need && -1 != food) return -1;
        return res + need;
    }
};

class Solution {
public:
    int minimumBuckets(const string& hamsters) {
        static constexpr int8_t table[5][2] = {
            {1, 4}, // start
            {1, 3}, // free '.'
            {1, 0}, // bucket
            {2, 4}, // '.H?'
            {2, -1}, // 'HH?'
        };
        int state = 0;
        int res = 0;
        for (const char h: hamsters) {
            const bool isH = ('H' == h);
            if ((isH && 3 == state) || (!isH && 3 <= state)) ++res;
            state = table[state][isH];
            // cout << format("{} = {} : {}\n", h, res, state);
            if (-1 == state) return -1;
        }
        if (4 == state) return -1;
        return res + (3 == state);
    }
};

class Solution {
public:
    int minimumBuckets(const string& hamsters) {
        int res = 0;
        const int N = hamsters.size();
        for (int i = 0; i < N; ++i) {
            if ('H' != hamsters[i]) continue;
            if (N > i + 1 && '.' == hamsters[i + 1]) {
                ++res;
                i += 2;
            } else if (0 <= i - 1 && '.' == hamsters[i - 1]) ++res;
            else return -1;
        }
        return res;
    }
};

// "H"
// ".HH.H.H.H.."
// ".......HH"
// "H.HH"