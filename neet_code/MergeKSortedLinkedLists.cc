#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};


struct CompareNodes{
    bool operator()(ListNode* n1, ListNode* n2) const {
        return n1->val > n2->val;
    }
};


ListNode* mergeKLists(vector<ListNode*>& lists) {
    // init - insert first node of each list into the mins heap
    priority_queue <ListNode*, vector<ListNode*>, CompareNodes> mins;
    for (ListNode* list : lists){
        if (list != nullptr){
            mins.push(list);
        }
    }    
    if (mins.empty()) return nullptr;

    // init - set first min node in heap as the list into which we'll append elements
    ListNode* result = mins.top();
    
    mins.pop();
    if (result->next != nullptr) mins.push(result->next);

    // pop min node at heap, add to final list, advance pointer and push back until nullptr
    ListNode* new_min;
    ListNode* next;
    ListNode* current = result;
    ListNode* current_next = current->next;

    while (!mins.empty()){
        if (mins.top() == current->next){ // next min node is in final list
            current = current->next;
            current_next = current->next;
            mins.pop();
            if (current_next != nullptr) mins.push(current);
        }
        else{ // next min node is a different list
            new_min = mins.top();
            next = mins.top()->next;

            current->next = new_min;
            new_min->next = current_next;
            current = current_next;
            
            mins.pop();
            mins.push(next);
        }

    }

    return result;
}


void PrintVector(const vector<int>& v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i) cout << ", ";
        cout << v[i];
    }
    cout << "]";
}

void Test(const vector<vector<int>>& input, const vector<int>& expected) {
    vector<ListNode*> lists;
    vector<ListNode*> allocated;

    // Build linked lists
    for (const auto& values : input) {
        ListNode dummy;
        ListNode* tail = &dummy;

        for (int x : values) {
            ListNode* node = new ListNode(x);
            allocated.push_back(node);
            tail->next = node;
            tail = node;
        }

        lists.push_back(dummy.next);
    }

    // Your implementation
    ListNode* result = mergeKLists(lists);

    // Collect output and detect cycles
    vector<int> actual;
    ListNode* curr = result;

    while (curr && actual.size() <= allocated.size()) {
        actual.push_back(curr->val);
        curr = curr->next;
    }

    bool passed = (actual == expected && curr == nullptr);

    cout << (passed ? "PASS" : "FAIL") << " | Expected: ";
    PrintVector(expected);
    cout << " | Actual: ";
    PrintVector(actual);

    if (curr != nullptr)
        cout << " (possible cycle!)";

    cout << '\n';

    // Free original nodes, regardless of rewiring
    for (ListNode* node : allocated)
        delete node;
}

int main() {
    // Standard example
    Test({{1, 4, 5}, {1, 3, 4}, {2, 6}},
         {1, 1, 2, 3, 4, 4, 5, 6});

    // No lists
    Test({}, {});

    // All empty lists
    Test({{}, {}, {}}, {});

    // One empty list
    Test({{}}, {});

    // Single node
    Test({{5}}, {5});

    // One list
    Test({{1, 2, 3, 4}}, {1, 2, 3, 4});

    // Two lists
    Test({{1, 3, 5}, {2, 4, 6}},
         {1, 2, 3, 4, 5, 6});

    // Lists of different lengths
    Test({{1, 10}, {2}, {3, 4, 5, 6, 7}},
         {1, 2, 3, 4, 5, 6, 7, 10});

    // Empty lists mixed with nonempty lists
    Test({{}, {1, 3}, {}, {2, 4}, {}},
         {1, 2, 3, 4});

    // Duplicates
    Test({{1, 1, 1}, {1, 1}, {1}},
         {1, 1, 1, 1, 1, 1});

    // Negative values
    Test({{-10, -5, 0}, {-8, -3, 2}, {-1, 4}},
         {-10, -8, -5, -3, -1, 0, 2, 4});

    // Lists with no overlapping ranges
    Test({{1, 2, 3}, {10, 11}, {20, 21}},
         {1, 2, 3, 10, 11, 20, 21});

    // Many single-node lists
    Test({{9}, {3}, {7}, {1}, {5}},
         {1, 3, 5, 7, 9});

    return 0;
}
