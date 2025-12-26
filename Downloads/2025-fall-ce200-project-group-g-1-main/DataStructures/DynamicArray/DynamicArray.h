#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

using namespace std;


template <typename T>
class DynamicArray {
private:
    T* data;          
    int capacity;     
    int size;         
    
public:
    
    DynamicArray(int cap = 10) {
        capacity = cap;
        size = 0;
        data = new T[capacity];
    }
    
    
    ~DynamicArray() {
        delete[] data;
    }
    
    
    void add(T item) {
        if (size >= capacity) {
            
            capacity = capacity * 2;
            T* newData = new T[capacity];
            
            
            for (int i = 0; i < size; i++) {
                newData[i] = data[i];
            }
            
            delete[] data;
            data = newData;    
        }
        data[size] = item;   
        size++;   
    }
    
    
    T get(int index) {
        if (index >= 0 && index < size) {
            return data[index];
        }
        return T();
    }
    
    
    void set(int index, T value) {
        if (index >= 0 && index < size) {
            data[index] = value;
        }
    }
    
    
    void removeLast() {  
        if (size > 0) {
    
            size--;
        }
    }
    
    
    int getSize() {
        return size;
    }
    
    
    bool isEmpty() {
        return size == 0;
    }
    
    
    void clear() {
        size = 0;
    }
};

#endif
