def insertion_sort(array: list[int]) -> list[int]:
    for i in range(1, len(array)):
        element = array[i]
        j = i

        while j > 0 and array[j - 1] > element:
            array[j] = array[j - 1]
            j -= 1

        array[j] = element

    return array


def main():
    test = [5, 4, 3, 2, 1]

    test = insertion_sort(test)

    print(*test)


if __name__ == "__main__":
    main()
