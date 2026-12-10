/**
 * Definition for singly linked list .
 * struct ListNode {
 * int val; 
 * ListNode *next;
 * ListNode(): val(0),next(nullptr) {}
 * ListNode (int x): val(x) , next ( nullptr) {}
 * LlistNode(int x, ListNode *next) : val(x),next(next) {}
 * };
 */

 class Solution {
    static ListNode* getKthNode(ListNode* curr , int k){
        while (curr && k > 0) {
            curr = curr->next;
            --k;
        }
        return curr;
    }

    public:
    ListNode* reverseKGroup(ListNode* head , int k) {
        if ( !head || k <= 1) return head;

        ListNode dummy(0,head);
        ListNode* groupPrev = &dummy;

        while (true) {
            ListNode* kth = getKthNode(groupPrev, k);
            if (!kth) break; //Fewer than k nodes remain , leave them untouched 

            ListNode* groupNext = kth->next;

            //reverse the k node in place ,starting prev at groupNext
            //stitches the new tail directly to the next group
            ListNode* prev = groupNext;
            ListNode* curr = groupPrev->next;
            while (curr != groupNext) {
                ListNode* nextTmp = curr->next;
                curr->next = prev;
                prev= curr;
                curr=nextTmp;
            }

            //reconnect the reversed group to the preceding part of the list 
            ListNode* newGroupTail= groupPrev->next;
            groupPrev->next=kth;
            groupPrev = newGroupTail;
            }

            return dummy.next; 
        }
    };