#include <iostream>
#include <unordered_map>

template <typename T>
class DoublyLinkedList{
    public:
        struct Node{
            T value;
            Node* next;
            Node* prev;
        }
        
        void push_back(T value){
            Node* n = new Node(value);
            
            _back->next->prev = n;
            n->next = _back->next->prev;

            _back->next = n;
            n->prev = _back;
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

        void remove(){

        }
    private:
        Node* _front = new Node(NULL);
        Node* _back = new Node(NULL);
};

class LRUCache {
public:
    LRUCache(int capacity) {
        
    }
    
    int get(int key) {
        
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