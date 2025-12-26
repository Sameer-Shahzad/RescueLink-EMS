#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include "Node.h"
#include "../../Public/SOS.struct.h"

using namespace std;



class PriorityQueue {
private:
    Node<SOS*>* head;     
    Node<SOS*>* tail;     
    int size;         
    
public:
    
    PriorityQueue();
    ~PriorityQueue();
    
    
    void insert(SOS* request);
    SOS* extractMax();
    SOS* peek();
    
    void display();
    
    bool isEmpty();
    
    int getSize();
};

#endif
