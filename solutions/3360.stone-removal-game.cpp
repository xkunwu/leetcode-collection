class Solution {
    /** 3360. Stone Removal Game
     * https://leetcode.com/problems/stone-removal-game/
     */
public:
    bool canAliceWin(int n) {
        int r = 10;
        while (1) {
            if (r > n) return false;
            n -= r--;
            if (r > n) return true;
            n -= r--;
        }
    }
};

class Solution {
public:
    bool canAliceWin(int n) {
        return (n >= 10 && n <= 18) || (n >= 27 && n <= 33) || (n >= 40 && n <= 44) || (n >= 49 && n <= 50);
    }
};