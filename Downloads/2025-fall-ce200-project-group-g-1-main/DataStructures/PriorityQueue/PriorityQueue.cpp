#include "PriorityQueue.h"
#include <iostream>

using namespace std;

PriorityQueue::PriorityQueue() {
    head = nullptr;
    tail = nullptr;
    size = 0;
}

PriorityQueue::~PriorityQueue() {
    Node<SOS*>* current = head;
    while (current) {
        Node<SOS*>* temp = current;
        current = current->getNext();
        delete temp;
    }
}

void PriorityQueue::insert(SOS* request) {
    Node<SOS*>* newNode = new Node<SOS*>(request);
    newNode->setNext(nullptr);
    newNode->setPrev(nullptr);
    
    if (!head) {
        head = tail = newNode;
        size++;
        return;
    }
    
    
    if (request->severity > head->getData()->severity) {
        newNode->setNext(head);
        head->setPrev(newNode);
        head = newNode;
        size++;
        return;
    }
    
    
    Node<SOS*>* current = head;
    while (current->getNext() && current->getNext()->getData()->severity >= request->severity) {
        current = current->getNext();
    }
    
    newNode->setNext(current->getNext());
    newNode->setPrev(current);
    
    if (current->getNext()) {
        current->getNext()->setPrev(newNode);
    } else {
        tail = newNode;
    }
    current->setNext(newNode);
    size++;
}

SOS* PriorityQueue::extractMax() {
    if (!head) {
        return nullptr;
    }
    
    Node<SOS*>* temp = head;
    SOS* data = head->getData();
    
    head = head->getNext();
    if (head) {
        head->setPrev(nullptr);
    } else {
        tail = nullptr;
    }
    
    delete temp;
    size--;
    return data;
}

SOS* PriorityQueue::peek() {
    if (head) {
        return head->getData();
    }
    return nullptr;
}

void PriorityQueue::display() {
    if (!head) {
        cout << "  No pending emergencies" << endl;
        return;
    }
    
    Node<SOS*>* current = head;
    int count = 1;
    
    while (current) {
        cout << "  " << count++ << ". Request #" << current->getData()->requestID;
        cout << " | Severity: " << current->getData()->severity;
        cout << " | Zone " << current->getData()->locationID;
        cout << " | " << current->getData()->status << endl;
        current = current->getNext();
    }
}

bool PriorityQueue::isEmpty() {
    return size == 0;
}

int PriorityQueue::getSize() {
    return size;
}
