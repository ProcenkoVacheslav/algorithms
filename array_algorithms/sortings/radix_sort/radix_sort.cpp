#include <iostream>

using namespace std;

void CountingSortByDigit(int* array, int size, int exp);
void RadixSort(int* array, int size);

int main() {
    int array[] = {5, 4, 3, 2, 1};
    int size = sizeof(array) / sizeof(array[0]);

    RadixSort(array, size);

    for (const auto& element : array) {
        cout << element << " ";
    }

    return 0;
}

void CountingSortByDigit(int* array, int size, int exp) {
    int* output = new int[size];
    int count[10] = {0};

    for (int i = 0; i < size; i++) {
        int digit = (array[i] / exp) % 10;
        count[digit]++;
    }

    for (int i = 1; i < 10; i++) {
        count[i] += count[i - 1];
    }

    for (int i = size - 1; i >= 0; i--) {
        int digit = (array[i] / exp) % 10;
        output[count[digit] - 1] = array[i];
        count[digit]--;
    }

    for (int i = 0; i < size; i++) {
        array[i] = output[i];
    }

    delete[] output;
}

void RadixSort(int* array, int size) {
    if (size <= 1) {
        return;
    }

    int max_val = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > max_val) {
            max_val = array[i];
        }
    }

    for (int exp = 1; max_val / exp > 0; exp *= 10) {
        CountingSortByDigit(array, size, exp);
    }
}
