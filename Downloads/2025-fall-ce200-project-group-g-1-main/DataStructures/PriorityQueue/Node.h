#ifndef NODE_H
#define NODE_H

template <typename T>
class Node {
private:
    T data;
    Node<T>* next;
    Node<T>* prev;

public:
    
    Node(T val) {
        data=val;
        next=nullptr;
        prev=nullptr;
    }

    
    ~Node() {}

    
    T getData() const {
        return data;
    }

    
    void setData(T val) {
        data = val;
    }

    
    Node<T>* getNext() const {
        return next;
    }

    
    void setNext(Node<T>* node) {
        next = node;
    }

    
    Node<T>* getPrev() const {
        return prev;
    }

    
    void setPrev(Node<T>* node) {
        prev = node;
    }
};

#endif
