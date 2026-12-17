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
            push_back(value);
        }

        Node* append(T value){
            // add new node, considerd most recently used
            Node* n = new Node(value);
            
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

        void pop(){ // remove least recently used
            Node* n = _back->next;

            _back->next->next->prev = _back;
            _back->next = _back->next->next;

            free(n);
        }

        void printList(){
            Node* n = _back->next;
            while (n != _front){
                cout << n->value << " ,";
                n = n->next;
            }
            cout << "\n";
        }

        void destory(){
            Node* n = _back->next;
            Node* p = _back;

            while (n != _front){
                free(p);
                p = n;
                n = n->next;
            }

            free(_front);
        }

    private:
        Node* _front = new Node{};
        Node* _back = new Node{};
};

class LRUCache {
public:
    LRUCache(int capacity) {
        
    }
    
    int get(int key) {
        return 0;
    }
    
    void put(int key, int value) {
        
    }
private:
    int capacity;

};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */

 int main(){

    DoublyLinkedList<int>::DoublyLinkedList<int>l;

    l.append(1);
    l.printList();

    return 0;
 }