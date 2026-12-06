#include <iostream>

using namespace std;

void SelectionSort(int* array, int size);

int main() {

    int array[] = {5, 4, 3, 2, 1};
    int size = sizeof(array) / sizeof(array[0]);

    SelectionSort(array, size);

    for (const auto& element : array) {
        cout << element << " ";
    }

    return 0;
}

void SelectionSort(int* array, int size) {
    for (int i = 0; i < size; i++) {
        int j = i;
        int minElement = array[j];
        int minElementNumber = j;

        while (j < size) {
            if (array[j] < minElement) {
                minElement = array[j];
                minElementNumber = j;
            }
            j++;
        }
        
        array[minElementNumber] = array[i];
        array[i] = minElement;
    }
} 
