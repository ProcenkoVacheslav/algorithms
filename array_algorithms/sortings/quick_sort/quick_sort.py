def partition(array: list[int], low: int, high: int) -> int:
    pivot = array[high]

    i = low - 1

    for j in range(low, high):
        if array[j] < pivot:
            i += 1
            array[i], array[j] = array[j], array[i]

    array[i + 1], array[high] = array[high], array[i + 1]
    return i + 1


def sort_helper(array: list[int], low: int, high: int) -> None:
    if low < high:
        pivot_index = partition(array, low, high)
        sort_helper(array, low, pivot_index - 1)
        sort_helper(array, pivot_index + 1, high)


def quick_sort(array: list[int]) -> list[int]:
    sort_helper(array, 0, len(array) - 1)

    return array


def main():
    test = [5, 4, 3, 2, 1]

    test = quick_sort(test)

    print(*test)


if __name__ == "__main__":
    main()
