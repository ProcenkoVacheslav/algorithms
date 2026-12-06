#include <iostream>

using namespace std;

void countingSort(int* array, int size) {
    if (size <= 0) {
        return;
    }

    int minElement = array[0];
    int maxElement = array[0];

    for (int i = 1; i < size; i++) {
        if (array[i] < minElement) {
            minElement = array[i];
        }
        if (array[i] > maxElement) {
            maxElement = array[i];
        }
    }

    int rangeSize = maxElement - minElement + 1;
    int* countings = new int[rangeSize]{0};

    for (int i = 0; i < size; i++) {
        countings[array[i] - minElement] += 1;
    }

    int arrayIndex = 0;
    for (int i = 0; i < rangeSize; i++) {
        for (int count = 0; count < countings[i]; ++count) {
            array[arrayIndex] = i + minElement;
            arrayIndex += 1;
        }
    }

    delete[] countings;
}

int main() {
    int test[] = {5, 4, 3, 2, 1};
    int size = sizeof(test) / sizeof(test[0]);

    countingSort(test, size);

    for (const auto& element : test) {
        cout << element << " ";
    }

    return 0;
}
