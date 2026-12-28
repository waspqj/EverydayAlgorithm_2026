#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:

    // 回文链表

    bool isPalindrome(ListNode* head) 
    {
        ListNode *slow = head, *fast = head->next;
        if(!fast) return true;

        bool singular = true;
        while(fast)
        {
            fast = fast->next;
            if(!fast) {singular = false; break;}
            fast = fast->next;
            slow = slow->next;
        }
        // 翻转left部分
        ListNode *beginl = head, *endl = (singular) ? slow : slow->next, *beginr = slow->next;
        ListNode *a = nullptr, *b = beginl, *c = beginl->next;
        while(b != endl)
        {
            b->next = a;
            a = b, b = c, c = c->next;
        }
        beginl = a;
        // 比较left & right
        while(beginl && beginr)
        {
            if(beginl->val != beginr->val) return false;
            beginl = beginl->next;
            beginr = beginr->next;
        }
        if(beginl || beginr) return false;

        return true;
    }


    // 三数之和
    // 注意去重
    vector<vector<int> > threeSum(vector<int>& num) 
    {
        if(num.empty()) return {};
        vector<vector<int> > result;
        sort(num.begin(), num.end());

        for(int i = 0; i < num.size(); )
        {
            int a = num[i];
            if(a > 0) break;
            int left = i + 1, right = num.size()-1;
            while(left < right)
            {
                int b = num[left], c = num[right];
                if(b + c + a > 0) right--;
                else if(b + c + a < 0) left++;
                else{
                    result.push_back({a, b, c});
                    int pre = num[left];
                    while(left < right && pre == num[++left]);
                    // pre = num[right];
                    // while(left < right && pre == num[right--]);
                } 
            }
            int pre = num[i];
            while(i < num.size() && pre == num[++i]);
            // while(i < num.size() && pre == num[i++]);
        }
        return result;
    }
};