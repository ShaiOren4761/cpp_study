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
    if (!head) return nullptr;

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
    ListNode* head = nullptr;
    ListNode* tail = nullptr;

    // Build linked list
    for (int x : input) {
        ListNode* node = new ListNode(x);
        allocated.push_back(node);

        if (!head) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
    }

    // Your implementation
    ListNode* reversed = reverseList(head);

    // Collect result and detect cycles
    vector<int> actual;
    ListNode* curr = reversed;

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

    // Safe cleanup
    for (ListNode* node : allocated)
        delete node;
}

int main() {
    Test({}, {});
    Test({1}, {1});
    Test({1, 2}, {2, 1});
    Test({1, 2, 3}, {3, 2, 1});
    Test({1, 2, 3, 4}, {4, 3, 2, 1});
    Test({1, 2, 3, 4, 5}, {5, 4, 3, 2, 1});
    Test({1, 2, 3, 4, 5, 6}, {6, 5, 4, 3, 2, 1});

    // Repeated values
    Test({1, 1, 2, 2, 3}, {3, 2, 2, 1, 1});

    // Negative values
    Test({-5, 0, 10, -2}, {-2, 10, 0, -5});

    return 0;
}
