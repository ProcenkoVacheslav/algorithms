def counting_sort(array: list[int]) -> list[int]:
    min_element = min(array)
    max_element = max(array)

    range_size = max_element - min_element + 1
    countings = [0] * range_size

    for element in array:
        countings[element - min_element] += 1

    result = []
    for i, element in enumerate(countings):
        result.extend([i + min_element] * element)

    return result


def main():
    test = [5, 4, 3, 2, 1]

    test = counting_sort(test)

    print(*test)


if __name__ == "__main__":
    main()
