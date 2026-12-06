#include <iostream>

using namespace std;

void BubbleSort(int* array, int size);

int main() {

    int array[] = {5, 4, 3, 2, 1};
    int size = sizeof(array) / sizeof(array[0]);

    BubbleSort(array, size);

    for (const auto& element : array) {
        cout << element << " ";
    }

    return 0;
}

void BubbleSort(int* array, int size) {
    for (int i = 0; i < size; i++) {
        bool swapped = false;

        for (int j = 0; j < size - i - 1; j++) {
            if (array[j + 1] < array[j]) {
                int templ = array[j + 1];
                array[j + 1] = array[j];
                array[j] = templ;
                swapped = true;
            }
        }

        if (!swapped) {
            break;
        }
    }
}
