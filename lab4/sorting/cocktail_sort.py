def _key_of(item, key):
    if key is None:
        return item
    return key(item)


def _out_of_order(left, right, key, reverse: bool) -> bool:
    left_key = _key_of(left, key)
    right_key = _key_of(right, key)
    if reverse:
        return left_key < right_key
    return left_key > right_key


def cocktail_sort(sequence, key=None, reverse: bool = False):
    """Sort a mutable sequence in place using cocktail (bidirectional bubble) sort.

    Works with ``list`` and other sequences that support index assignment.
    ``key`` is the same idea as in ``list.sort``.
    """
    size = len(sequence)
    if size < 2:
        return sequence
    start = 0
    end = size - 1
    swapped = True
    while swapped:
        swapped = False
        for index in range(start, end):
            if _out_of_order(sequence[index], sequence[index + 1], key, reverse):
                sequence[index], sequence[index + 1] = sequence[index + 1], sequence[index]
                swapped = True
        if not swapped:
            break
        end -= 1
        swapped = False
        for index in range(end, start, -1):
            if _out_of_order(sequence[index - 1], sequence[index], key, reverse):
                sequence[index - 1], sequence[index] = sequence[index], sequence[index - 1]
                swapped = True
        start += 1
    return sequence
