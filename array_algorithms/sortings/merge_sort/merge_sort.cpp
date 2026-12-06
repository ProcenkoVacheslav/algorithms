#include <iostream>

using namespace std;

int* Merge(int* left, int leftSize, int* right, int rightSize);
int* MergeSort(int* array, int size);

int main() {
    int test[] = {5, 4, 3, 2, 1};
    int size = sizeof(test) / sizeof(test[0]);

    int* sorted = MergeSort(test, size);
    
    for (int i = 0; i < size; i++) {
        cout << sorted[i] << " ";
    }

    delete[] sorted;

    return 0;
}

int* Merge(int* left, int leftSize, int* right, int rightSize) {
    int* result = new int[leftSize + rightSize];

    int i = 0, j = 0;

    while (i < leftSize && j < rightSize) {
        if (left[i] <= right[j]) {
            result[i + j] = left[i];
            i++;
        }
        else {
            result[i + j] = right[j];
            j++;
        }
    }

    for (int k = i; k < leftSize; k++) {
        result[k + j] = left[k];
    }
    for (int k = j; k < rightSize; k++) {
        result[k + i] = right[k];
    }

    return result;
}

int* MergeSort(int* array, int size) {
    if (size <= 1) {
        int* copy = new int[size];
        if (size == 1) {
            copy[0] = array[0];
        }

        return copy;
    }

    int mid = size / 2;
    int leftSize = mid;
    int rightSize = size - mid;

    int* left = new int[leftSize];
    int* right = new int[rightSize];

    for (int i = 0; i < leftSize; i++) {
        left[i] = array[i];
    }
    for (int i = 0; i < rightSize; i++) {
        right[i] = array[mid + i];
    }

    int* sortedLeft = MergeSort(left, leftSize);
    int* sortedRight = MergeSort(right, rightSize);


    delete[] left;
    delete[] right;

    int* result = Merge(sortedLeft, leftSize, sortedRight, rightSize);

    delete[] sortedLeft;
    delete[] sortedRight;

    return result;
}
