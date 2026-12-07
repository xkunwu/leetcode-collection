/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
    /** 92. Reverse Linked List II
     * https://leetcode.com/problems/reverse-linked-list-ii/
     */
public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        // if (left == right) return head;
        ListNode* pBeforeLeft = nullptr;
        ListNode* pR = head;
        while (0 < --left) {
            pBeforeLeft = pR;
            pR = pR->next;
            // --right;
        }
        ListNode* pL = pR; // at left
        ListNode* rev = pR;
        ListNode* pAfterRight = pR->next;
        right -= left + 1;
        while (0 < --right) {
            rev = pAfterRight;
            pAfterRight = pAfterRight->next;
            rev->next = pR;
            pR = rev;
        }
        pL->next = pAfterRight;
        if (nullptr == pBeforeLeft) head = rev;
        else pBeforeLeft->next = rev;
        return head;
    }
};