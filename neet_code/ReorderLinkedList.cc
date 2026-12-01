#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

ListNode* reverseList(ListNode* head) {
    if (head == nullptr) return nullptr;

    ListNode* prev = nullptr;
    ListNode* next;

    while(head != nullptr){
        next = head->next;

        head->next = prev;
        prev = head;
        head = next;
    }

    return prev;
}

ListNode* midElement(ListNode* head){
    if (head == nullptr) return nullptr;
    
    ListNode* slow = head;
    ListNode* fast = head->next;

    while(fast != nullptr && fast->next != nullptr){
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

void reorderList(ListNode* head){
    if (head == nullptr || head->next == nullptr) return;

    // split at center

    ListNode* h1 = head;
    ListNode* h2 = midElement(head);

    // cutoff the linked list at the center
    ListNode* cut = h2;
    h2 = h2->next;
    cut->next = nullptr;

    // reverse second half
    
    h2 = reverseList(h2);

    // merge half1[0] -> half2[0] -> half1[1]

    ListNode* h1Next = h1->next;
    ListNode* h2Next = h2->next;

    while (h2Next != nullptr){
        h1->next = h2;
        h2->next = h1Next;

        h1 = h1Next;
        h1Next = h1->next;
        h2 = h2Next;
        h2Next = h2Next->next;
    }

    h1->next = h2;
    h2->next = h1Next;
}


void PrintVector(const vector<int>& v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i) cout << ", ";
        cout << v[i];
    }
    cout << "]";
}

void Test(const vector<int>& input, const vector<int>& expected) {
    vector<ListNode*> allocated;
    ListNode dummy;
    ListNode* tail = &dummy;

    for (int x : input) {
        ListNode* node = new ListNode(x);
        allocated.push_back(node);
        tail->next = node;
        tail = node;
    }

    ListNode* head = dummy.next;

    reorderList(head);

    vector<int> actual;
    ListNode* curr = head;

    // Limit traversal to detect accidental cycles.
    while (curr && actual.size() <= input.size()) {
        actual.push_back(curr->val);
        curr = curr->next;
    }

    bool passed = (actual == expected && curr == nullptr);

    cout << (passed ? "PASS" : "FAIL") << " | Input: ";
    PrintVector(input);
    cout << " | Expected: ";
    PrintVector(expected);
    cout << " | Actual: ";
    PrintVector(actual);

    if (curr != nullptr)
        cout << " (possible cycle!)";

    cout << '\n';

    // Delete original nodes safely, even if links changed.
    for (ListNode* node : allocated)
        delete node;
}

int main() {
    Test({}, {});
    Test({1}, {1});
    Test({1, 2}, {1, 2});
    Test({1, 2, 3}, {1, 3, 2});
    Test({1, 2, 3, 4}, {1, 4, 2, 3});
    Test({1, 2, 3, 4, 5}, {1, 5, 2, 4, 3});
    Test({1, 2, 3, 4, 5, 6}, {1, 6, 2, 5, 3, 4});
    Test({1, 2, 3, 4, 5, 6, 7}, {1, 7, 2, 6, 3, 5, 4});
    Test({1, 2, 3, 4, 5, 6, 7, 8}, {1, 8, 2, 7, 3, 6, 4, 5});

    // Repeated values
    Test({1, 1, 2, 2, 3}, {1, 3, 1, 2, 2});

    return 0;
}