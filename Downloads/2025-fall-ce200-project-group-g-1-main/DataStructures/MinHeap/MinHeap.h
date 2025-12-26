#ifndef MINHEAP_H
#define MINHEAP_H

#include <iostream>
using namespace std;

template <typename T>
class MinHeap {
private:
    T* heap;          
    int capacity;      
    int size;          
    
    bool (*compare)(const T&, const T&);
    
    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            
            if (compare(heap[index], heap[parent])) {
                T temp = heap[index];
                heap[index] = heap[parent];
                heap[parent] = temp;
                index = parent;
            } else {
                break;
            }
        }
    }
    
    void heapifyDown(int index) {
        while (true) {
            int smallest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            
            if (left < size && compare(heap[left], heap[smallest])) {
                smallest = left;
            }
            
            if (right < size && compare(heap[right], heap[smallest])) {
                smallest = right;
            }
            
            if (smallest != index) {
                T temp = heap[index];
                heap[index] = heap[smallest];
                heap[smallest] = temp;
                index = smallest;
            } else {
                break;
            }
        }
    }

public:

    MinHeap(int cap, bool (*comp)(const T&, const T&)) {
        capacity = cap;
        size = 0;
        heap = new T[capacity];
        compare = comp;
    }
    
    ~MinHeap() {
        delete[] heap;
    }
    

    void insert(const T& element) {
        if (size >= capacity) {
            std::cerr << "Heap is full, cannot insert"<<endl;
            return;
        }
        
        heap[size] = element;
        heapifyUp(size);
        size++;
    }
    
    T extractMin() {
        if (isEmpty()) {
            cerr << "Heap is empty, cannot extract"<<endl;
            return T();
        }
        
        T minElement = heap[0];
        heap[0] = heap[size - 1];
        size--;
        
        if (size > 0) {
            heapifyDown(0);
        }
        
        return minElement;
    }
    
    T peek() const {
        if (isEmpty()) {
            cerr << "Heap is empty"<<endl;
            return T();
        }
        return heap[0];
    }
    
    bool isEmpty() const {
        return size == 0;
    }
    
    int getSize() const {
        return size;
    }
    
    int getCapacity() const {
        return capacity;
    }
    
    void display() const {
        cout << "Heap contents: " << endl;
        for (int i = 0; i < size; i++) {
            cout << heap[i] << " ";
        }
        cout <<  endl;
    }
};

#endif
