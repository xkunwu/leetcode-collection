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
        ListNode* pL1 = nullptr; // before left
        ListNode* pR = head;
        while (--left) {
            pL1 = pR;
            pR = pR->next;
            --right;
        }
        ListNode* pL = pR; // at left
        ListNode* rev = pR;
        ListNode* pR1 = pR->next; // after right
        while (--right) {
            rev = pR1;
            pR1 = pR1->next;
            rev->next = pR;
            pR = rev;
        }
        pL->next = pR1;
        if (nullptr == pL1) head = rev;
        else pL1->next = rev;
        return head;
    }
};