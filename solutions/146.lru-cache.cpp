class LRUCache {
    /** 146. LRU Cache
     * https://leetcode.com/problems/lru-cache/
     */
    typedef list<pair<int, int>> List;
    typedef List::iterator pn;
    unordered_map<int, pn> M;
    List V;
    int _capacity;
public:
    LRUCache(int capacity) {
        _capacity = capacity;
    }
    
    int get(int key) {
        auto it = M.find(key);
        if (M.end() == it) return -1;
        V.splice(V.begin(), V, it->second);
        // cout << key << ": ";
        // for (auto x: V) { cout << x.first << ','; } cout << endl;
        return it->second->second;
    }
    
    void put(int key, int value) {
        auto it = M.find(key);
        if (M.end() != it) {
            V.splice(V.begin(), V, it->second);
            it->second->second = value;
            return;
        }
        if (V.size() == _capacity) {
            M.erase(V.back().first);
            V.pop_back();
        }
        V.emplace_front(key, value);
        M[key] = V.begin();
        // cout << key << ',' << value << ": ";
        // for (auto x: V) { cout << x.first << ','; } cout << endl;
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */