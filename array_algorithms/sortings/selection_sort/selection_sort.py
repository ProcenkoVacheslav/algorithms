def selection_sort(array: list[int]) -> list[int]:
    size = len(array)

    for i in range(size):
        j = i
        min_element = array[j]
        min_element_number = j

        while j < size:
            if array[j] < min_element:
                min_element = array[j]
                min_element_number = j
            j += 1

        array[i], array[min_element_number] = array[min_element_number], array[i]

    return array


def main():
    test = [5, 4, 3, 2, 1]

    test = selection_sort(test)

    print(*test)


if __name__ == "__main__":
    main()
