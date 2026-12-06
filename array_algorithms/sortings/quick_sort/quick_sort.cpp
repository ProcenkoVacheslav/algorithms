#include <iostream>

using namespace std;

int Partition(int* array, int low, int high);
void SortHelper(int* array, int low, int high);
void QuickSort(int* array, int size);

int main() {

    int test[] = {5, 4, 3, 2, 1};
    int size = sizeof(test) / sizeof(test[0]);

    QuickSort(test, size);

    for (const auto& element : test) {
        cout << element << " ";
    }

    return 0;
}

int Partition(int* array, int low, int high) {
    int pivot = array[high];

    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (array[j] < pivot) {
            i++;
            int templ = array[i];
            array[i] = array[j];
            array[j] = templ;
        }
    }

    int templ = array[i + 1];
    array[i + 1] = array[high];
    array[high] = templ;

    return i + 1;
}

void SortHelper(int* array, int low, int high) {
    if (low < high) {
        int pivotIndex = Partition(array, low, high);
        SortHelper(array, low, pivotIndex - 1);
        SortHelper(array, pivotIndex + 1, high);
    }
}

void QuickSort(int* array, int size) {
    SortHelper(array, 0, size - 1);
}
