#ifndef BUBBLESORT_H
#define BUBBLESORT_H

#include <iostream>

using namespace std;


template <typename T>
class BubbleSort {
public:
   
    static void sort(T* arr, int size, bool (*compare)(T, T)) {
        if (arr == nullptr || size <= 0) {
            return;
        }

        for (int i = 0; i < size - 1; i++) {
            bool swapped = false;
            
            for (int j = 0; j < size - i - 1; j++) {
                if (compare(arr[j], arr[j + 1])) {
                    T temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                    swapped = true;
                }
            }
            
            if (!swapped) {
                break;
            }
        }
    }
};

#endif
