def buble_sort(array: list[int]) -> list[int]:
    size = len(array)

    for i in range(size):
        swapped = False
        for j in range(0, size - 1 - i):
            if array[j] > array[j + 1]:
                array[j + 1], array[j] = array[j], array[j + 1]
                swapped = True

        if not swapped:
            break

    return array


def main():
    test = [5, 4, 3, 2, 1]

    test = buble_sort(test)

    print(*test)


if __name__ == "__main__":
    main()
