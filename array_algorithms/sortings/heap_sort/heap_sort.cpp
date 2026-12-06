#include <iostream>

using namespace std;

void Heapify(int* array, int size, int i);
void HeapSort(int* array, int size);

int main() {
    int test[] = {5, 4, 3, 2, 1};
    int size = sizeof(test) / sizeof(test[0]);

    HeapSort(test, size);

    for (const auto& element : test) {
        cout << element << " ";
    }

    return 0;
}

void Heapify(int* array, int size, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size && array[left] > array[largest]) {
        largest = left;
    }

    if (right < size && array[right] > array[largest]) {
        largest = right;
    }

    if (largest != i) {
        int templ = array[i];
        array[i] = array[largest];
        array[largest] = templ;

        Heapify(array, size, largest);
    }
}

void HeapSort(int* array, int size) {
    for (int i = size / 2 - 1; i > -1; i--) {
        Heapify(array, size, i);
    }

    for (int i = size - 1; i > 0; i--) {
        int templ = array[i];
        array[i] = array[0];
        array[0] = templ;

        Heapify(array, i, 0);
    }
}
