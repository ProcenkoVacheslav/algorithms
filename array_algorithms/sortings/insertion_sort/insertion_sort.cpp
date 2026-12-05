#include <iostream>

using namespace std;

void InsertionSort(int* array, int size);

int main() {

    int test[] = {5, 4, 3, 2, 1};
    int size = sizeof(test) / sizeof(test[0]);

    InsertionSort(test, size);

    for (int i = 0; i < size; i++) {
        cout << test[i] << " ";
    }

    return 0;
}

void InsertionSort(int* array, int size) {
    for (int i = 1; i < size; i++) {
        int element = array[i];
        int j = i;

        while (j > 0 && array[j - 1] > element) {
            array[j] = array[j - 1]; 
            j--;
        }
        array[j] = element;
    }
}
