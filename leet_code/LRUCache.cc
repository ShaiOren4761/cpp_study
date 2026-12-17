#include <iostream>
#include <unordered_map>

using namespace std;

template <typename T>
class DoublyLinkedList{
    public:
        struct Node{
            T value;
            Node* next;
            Node* prev;
        };

        DoublyLinkedList(){
            _back->next = _front;
            _front->prev = _back;
        }
        
        DoublyLinkedList(T value) : DoublyLinkedList() {
            append(value);
        }

        ~DoublyLinkedList(){
            Node* n = _back;
            Node* next;

            while (n != nullptr){
                next = n->next;
                delete(n);
                n = next;
            }
        }

        Node* append(T value){
            // add new node, considerd most recently used
            Node* n = new Node{value};
            
            _front->prev->next = n;
            n->prev = _front->prev;

            _front->prev = n;
            n->next = _front;

            return n;
        }

        void to_front(Node* n){
            // remove n from current position
            n->prev->next = n->next;
            n->next->prev = n->prev;

            // attach n to front
            n->next = _front;
            n->prev = _front->prev;

            // adjust front's ptrs
            _front->prev->next = n;
            _front->prev = n;
        }

        Node* leastRecenclyUsed(){
            return _back->next;
        }

        void pop(){ // remove least recently used
            Node* n = _back->next;

            _back->next->next->prev = _back;
            _back->next = _back->next->next;

            delete(n);
        }

        void printList(){
            Node* n = _back->next;
            while (n != _front){
                cout << n->value << " ,";
                n = n->next;
            }
            cout << "\n";
        }


    private:
        Node* _front = new Node{};
        Node* _back = new Node{};
};

using Node = DoublyLinkedList<int>::Node;
class LRUCache {
public:

    LRUCache(int capacity) {
       this->capacity = capacity; 
    }
    
    int get(int key) {
        if (!cache.count(key)) return -1;

        recency.to_front(cache[key].second);
        return cache[key].first;
    }
    
    void put(int key, int value) {
        if (cache.size() == capacity && !cache.count(key)){
            int lru = recency.leastRecenclyUsed()->value;
            
            cache.erase(lru);
            recency.pop();
        }
        Node* n;
        if (cache.count(key)){
            n = cache[key].second;
            recency.to_front(n);
        }
        else n = recency.append(key);
         
        cache[key] = {value,n};
    }

    void printCache(){
        cout << "cache content: " << "\n";

        for (auto vals: cache){
            cout << vals.first << ": " << vals.second.first << "." << "\n"; 
        }

        cout << "recency list: " << "\n";
        recency.printList();
    }
private:
    int capacity;
    DoublyLinkedList<int> recency;
    unordered_map<int, pair<int, Node*>> cache;


};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */

int main() {
    LRUCache cache(2);

    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(1, 100);

    cache.printCache();

    cache.put(3, 30);

    cout << cache.get(1) << endl; // Expected: 100
    cout << cache.get(2) << endl; // Expected: -1

    return 0;
}