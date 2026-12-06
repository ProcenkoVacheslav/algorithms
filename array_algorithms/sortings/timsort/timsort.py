MIN_MERGE = 32


def calc_min_run(n: int) -> int:
    r = 0
    while n >= MIN_MERGE:
        r |= n & 1
        n >>= 1
    return n + r


def insertion_sort(arr: list[int], left: int, right: int) -> None:
    for i in range(left + 1, right + 1):
        key = arr[i]
        j = i - 1
        while j >= left and arr[j] > key:
            arr[j + 1] = arr[j]
            j -= 1
        arr[j + 1] = key


def merge(arr: list[int], left: int, mid: int, right: int) -> None:
    left_part = arr[left : mid + 1]
    right_part = arr[mid + 1 : right + 1]

    i = 0
    j = 0
    k = left

    while i < len(left_part) and j < len(right_part):
        if left_part[i] <= right_part[j]:
            arr[k] = left_part[i]
            i += 1
        else:
            arr[k] = right_part[j]
            j += 1
        k += 1

    while i < len(left_part):
        arr[k] = left_part[i]
        i += 1
        k += 1

    while j < len(right_part):
        arr[k] = right_part[j]
        j += 1
        k += 1


def timsort(arr: list[int]) -> list[int]:
    n = len(arr)
    if n < 2:
        return arr

    min_run = calc_min_run(n)
    runs = []
    i = 0

    while i < n:
        run_start = i
        i += 1

        if i < n:
            if arr[i] < arr[run_start]:
                while i < n and arr[i] < arr[i - 1]:
                    i += 1
                arr[run_start:i] = arr[run_start:i][::-1]
            else:
                while i < n and arr[i] >= arr[i - 1]:
                    i += 1

        run_end = min(run_start + min_run, n)
        if run_end > i:
            i = run_end
        insertion_sort(arr, run_start, i - 1)
        runs.append((run_start, i - 1))

        while len(runs) > 1:
            if len(runs) >= 3:
                x_start, x_end = runs[-3]
                y_start, y_end = runs[-2]
                z_start, z_end = runs[-1]
                len_x = x_end - x_start + 1
                len_y = y_end - y_start + 1
                len_z = z_end - z_start + 1

                if len_x <= len_y + len_z or len_y <= len_z:
                    if len_x < len_z:
                        merge(arr, x_start, x_end, y_end)
                        runs[-3] = (x_start, y_end)
                        runs.pop(-2)
                    else:
                        merge(arr, y_start, y_end, z_end)
                        runs[-2] = (y_start, z_end)
                        runs.pop(-1)
                else:
                    break
            elif len(runs) == 2:
                y_start, y_end = runs[-2]
                z_start, z_end = runs[-1]
                if (y_end - y_start + 1) <= (z_end - z_start + 1):
                    merge(arr, y_start, y_end, z_end)
                    runs[-2] = (y_start, z_end)
                    runs.pop(-1)
                else:
                    break

    while len(runs) > 1:
        y_start, y_end = runs[-2]
        z_start, z_end = runs[-1]
        merge(arr, y_start, y_end, z_end)
        runs[-2] = (y_start, z_end)
        runs.pop(-1)

    return arr


def main():
    test = [5, 21, 7, 23, 19, 10, 12, 11, 9, 8, 1, 2, 3, 4, 6]

    test = timsort(test)

    print(*test)


if __name__ == "__main__":
    main()
