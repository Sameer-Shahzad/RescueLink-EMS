#ifndef MERGESORT_H
#define MERGESORT_H

using namespace std;

template <typename T>
class MergeSort {
private:

    static void merge(T* arr, int left, int mid, int right, bool (*compare)(T, T)) {
        int n1 = mid - left + 1;
        int n2 = right - mid;
        
        T* leftArr = new T[n1];
        T* rightArr = new T[n2];
        
        for (int i = 0; i < n1; i++) {
            leftArr[i] = arr[left + i];
        }
        for (int j = 0; j < n2; j++) {
            rightArr[j] = arr[mid + 1 + j];
        }
        
        int i = 0;   
        int j = 0;    
        int k = left;  
        
        while (i < n1 && j < n2) {
            if (compare(leftArr[i], rightArr[j])) {
                arr[k] = leftArr[i];
                i++;
            } else {
                arr[k] = rightArr[j];
                j++;
            }
            k++;
        }
        
        while (i < n1) {
            arr[k] = leftArr[i];
            i++;
            k++;
        }
        
        while (j < n2) {
            arr[k] = rightArr[j];
            j++;
            k++;
        }
        
        delete[] leftArr;
        delete[] rightArr;
    }
    
    static void sortHelper(T* arr, int left, int right, bool (*compare)(T, T)) {
        if (left < right) {
            int mid = left + (right - left) / 2;
            
            sortHelper(arr, left, mid, compare);
            sortHelper(arr, mid + 1, right, compare);

            merge(arr, left, mid, right, compare);
        }
    }
    
public:

    static void sort(T* arr, int size, bool (*compare)(T, T)) {
        if (size > 1) {
            sortHelper(arr, 0, size - 1, compare);
        }
    }
};

#endif
