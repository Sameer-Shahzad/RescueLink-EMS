#ifndef COUNTINGSORT_H
#define COUNTINGSORT_H

#include <iostream>

using namespace std;

template <typename T>
class CountingSort {
public:
    
    static void sort(T* arr, int size, int (*getKey)(T), int maxKey, bool ascending = false) {
        if (arr == nullptr || size <= 0 || maxKey < 0) {
            return;
        }

        int* count = new int[maxKey + 1];
        for (int i = 0; i <= maxKey; i++) {
            count[i] = 0;
        }

        for (int i = 0; i < size; i++) {
            int key = getKey(arr[i]);
            if (key >= 0 && key <= maxKey) {
                count[key]++;
            }
        }

        for (int i = 1; i <= maxKey; i++) {
            count[i] += count[i - 1];
        }

        T* output = new T[size];

        if (ascending) {
            for (int i = 0; i < size; i++) {
                int key = getKey(arr[i]);
                if (key >= 0 && key <= maxKey) {
                    output[count[key] - 1] = arr[i];
                    count[key]--;
                }
            }
        } else {
            for (int i = size - 1; i >= 0; i--) {
                int key = getKey(arr[i]);
                if (key >= 0 && key <= maxKey) {
                    output[count[key] - 1] = arr[i];
                    count[key]--;
                }
            }
        }

        for (int i = 0; i < size; i++) {
            arr[i] = output[i];
        }

        delete[] count;
        delete[] output;
    }

    static void sortDescending(T* arr, int size, int (*getKey)(T), int maxKey) {
        sort(arr, size, getKey, maxKey, false);
    }
};

#endif