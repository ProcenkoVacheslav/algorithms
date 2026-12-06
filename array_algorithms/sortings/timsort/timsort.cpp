#include <iostream>

const int MIN_MERGE = 32;

using namespace std;

class Run {
public:
    int start;
    int end;
};

int min_val(int a, int b) {
    return (a < b) ? a : b;
}

void reverse_array(int* arr, int left, int right) {
    while (left < right) {
        int temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;
        ++left;
        --right;
    }
}

int calc_min_run(int n) {
    int r = 0;
    while (n >= MIN_MERGE) {
        r |= (n & 1);
        n >>= 1;
    }
    return n + r;
}

void insertion_sort(int* arr, int left, int right) {
    for (int i = left + 1; i <= right; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= left && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

void merge(int* arr, int left, int mid, int right) {
    int len1 = mid - left + 1;
    int len2 = right - mid;

    int* left_part = new int[len1];
    int* right_part = new int[len2];

    for (int i = 0; i < len1; ++i) {
        left_part[i] = arr[left + i];
    }
    for (int j = 0; j < len2; ++j) {
        right_part[j] = arr[mid + 1 + j];
    }

    int i = 0;
    int j = 0;
    int k = left;

    while (i < len1 && j < len2) {
        if (left_part[i] <= right_part[j]) {
            arr[k++] = left_part[i++];
        } else {
            arr[k++] = right_part[j++];
        }
    }

    while (i < len1) {
        arr[k++] = left_part[i++];
    }

    while (j < len2) {
        arr[k++] = right_part[j++];
    }

    delete[] left_part;
    delete[] right_part;
}

void timsort(int* arr, int n) {
    if (n < 2) return;

    int min_run = calc_min_run(n);

    Run* runs = new Run[n];
    int stack_size = 0;

    int i = 0;

    while (i < n) {
        int run_start = i;
        ++i;

        if (i < n) {
            if (arr[i] < arr[run_start]) {
                while (i < n && arr[i] < arr[i - 1]) {
                    ++i;
                }
                reverse_array(arr, run_start, i - 1);
            } else {
                while (i < n && arr[i] >= arr[i - 1]) {
                    ++i;
                }
            }
        }

        int run_end = min_val(run_start + min_run, n);
        if (run_end > i) {
            i = run_end;
        }
        insertion_sort(arr, run_start, i - 1);

        runs[stack_size].start = run_start;
        runs[stack_size].end = i - 1;
        ++stack_size;

        while (stack_size > 1) {
            if (stack_size >= 3) {
                int x_start = runs[stack_size - 3].start;
                int x_end   = runs[stack_size - 3].end;
                int y_start = runs[stack_size - 2].start;
                int y_end   = runs[stack_size - 2].end;
                int z_start = runs[stack_size - 1].start;
                int z_end   = runs[stack_size - 1].end;

                int len_x = x_end - x_start + 1;
                int len_y = y_end - y_start + 1;
                int len_z = z_end - z_start + 1;

                if (len_x <= len_y + len_z || len_y <= len_z) {
                    if (len_x < len_z) {
                        merge(arr, x_start, x_end, y_end);
                        runs[stack_size - 3].end = y_end;
                        runs[stack_size - 2] = runs[stack_size - 1];
                        --stack_size;
                    } else {
                        merge(arr, y_start, y_end, z_end);
                        runs[stack_size - 2].end = z_end;
                        --stack_size;
                    }
                } else {
                    break;
                }
            } else if (stack_size == 2) {
                int y_start = runs[stack_size - 2].start;
                int y_end   = runs[stack_size - 2].end;
                int z_start = runs[stack_size - 1].start;
                int z_end   = runs[stack_size - 1].end;

                int len_y = y_end - y_start + 1;
                int len_z = z_end - z_start + 1;

                if (len_y <= len_z) {
                    merge(arr, y_start, y_end, z_end);
                    runs[stack_size - 2].end = z_end;
                    --stack_size;
                } else {
                    break;
                }
            }
        }
    }

    while (stack_size > 1) {
        int y_start = runs[stack_size - 2].start;
        int y_end   = runs[stack_size - 2].end;
        int z_start = runs[stack_size - 1].start;
        int z_end   = runs[stack_size - 1].end;

        merge(arr, y_start, y_end, z_end);
        runs[stack_size - 2].end = z_end;
        --stack_size;
    }

    delete[] runs;
}

int main() {
    int test[] = {5, 21, 7, 23, 19, 10, 12, 11, 9, 8, 1, 2, 3, 4, 6};
    int n = sizeof(test) / sizeof(test[0]);

    timsort(test, n);

    for (const auto& element : test) {
        cout << element << " ";
    }

    return 0;
}
