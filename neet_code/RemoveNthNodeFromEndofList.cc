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

// method 1: count len, remove at correct index
ListNode* removeNthFromEnd_1(ListNode* head, int n) {
    // count length
    int len = 0;
    ListNode* temp = head;
    while (temp != nullptr){
        len++;
        temp = temp->next;
    }

    if (n <= 0 || n > len) return nullptr;

    // remove at length - n position
    int target = len - n;
    if (target < 0) return nullptr;
    if (target == 0) return head->next;


    target--;
    temp = head;
    while (target){
        temp = temp->next;
        target--;
    }

    temp->next = temp->next->next;

    return head;
}

// method 2: 2 pointers - n distance between them
ListNode* removeNthFromEnd(ListNode* head, int n) {
    if (n <= 0) return nullptr;

    ListNode* nptr = head;

    while (n){
        if (nptr == nullptr) return nullptr;
        nptr = nptr->next;
        n--;
    }

    if (nptr == nullptr) return head->next;

    ListNode* first = head;
    nptr = nptr->next;
    while (nptr != nullptr){
        nptr = nptr->next;
        head = head->next;
    }

    head->next = head->next->next;
    return first;
}



void PrintVector(const vector<int>& v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i) cout << ", ";
        cout << v[i];
    }
    cout << "]";
}

void Test(const vector<int>& input, int n, const vector<int>& expected) {
    vector<ListNode*> allocated;
    ListNode dummy;
    ListNode* tail = &dummy;

    // Build linked list
    for (int x : input) {
        ListNode* node = new ListNode(x);
        allocated.push_back(node);
        tail->next = node;
        tail = node;
    }

    ListNode* head = dummy.next;

    // Your implementation
    ListNode* result = removeNthFromEnd(head, n);

    // Collect values, detecting cycles
    vector<int> actual;
    ListNode* curr = result;

    while (curr && actual.size() <= input.size()) {
        actual.push_back(curr->val);
        curr = curr->next;
    }

    bool passed = (actual == expected && curr == nullptr);

    cout << (passed ? "PASS" : "FAIL") << " | Input: ";
    PrintVector(input);
    cout << " | n = " << n << " | Expected: ";
    PrintVector(expected);
    cout << " | Actual: ";
    PrintVector(actual);

    if (curr != nullptr)
        cout << " (possible cycle!)";

    cout << '\n';

    // Safe cleanup of all originally allocated nodes
    for (ListNode* node : allocated)
        delete node;
}

int main() {
    Test({1}, 1, {});

    Test({1, 2}, 1, {1});
    Test({1, 2}, 2, {2});

    Test({1, 2, 3}, 1, {1, 2});
    Test({1, 2, 3}, 2, {1, 3});
    Test({1, 2, 3}, 3, {2, 3});

    Test({1, 2, 3, 4, 5}, 1, {1, 2, 3, 4});
    Test({1, 2, 3, 4, 5}, 2, {1, 2, 3, 5});
    Test({1, 2, 3, 4, 5}, 3, {1, 2, 4, 5});
    Test({1, 2, 3, 4, 5}, 5, {2, 3, 4, 5});

    // Repeated values
    Test({7, 7, 7, 7}, 2, {7, 7, 7});

    // Negative values
    Test({-3, 0, 8, -1}, 3, {-3, 8, -1});

    return 0;
}
