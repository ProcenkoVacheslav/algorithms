def counting_sort_by_digit(array: list[int], exp: int) -> list[int]:
    n = len(array)
    output = [0] * n
    count = [0] * 10

    for num in array:
        digit = (num // exp) % 10
        count[digit] += 1

    for i in range(1, 10):
        count[i] += count[i - 1]

    for i in range(n - 1, -1, -1):
        digit = (array[i] // exp) % 10
        output[count[digit] - 1] = array[i]
        count[digit] -= 1

    return output


def radix_sort(array: list[int]) -> list[int]:
    if not array:
        return array

    max_val = max(array)
    exp = 1

    while max_val // exp > 0:
        array = counting_sort_by_digit(array, exp)
        exp *= 10

    return array


def main():
    test = [5, 4, 3, 2, 1]

    test = radix_sort(test)

    print(*test)


if __name__ == "__main__":
    main()
