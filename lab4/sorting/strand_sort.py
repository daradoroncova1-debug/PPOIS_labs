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


def _fits_strand(item, strand, key, reverse: bool) -> bool:
    return not _out_of_order(strand[-1], item, key, reverse)


def _merge(left, right, key, reverse: bool):
    """Merge two already-sorted sequences, taking from ``left`` on ties."""
    merged = []
    left_index = 0
    right_index = 0
    while left_index < len(left) and right_index < len(right):
        if _out_of_order(left[left_index], right[right_index], key, reverse):
            merged.append(right[right_index])
            right_index += 1
        else:
            merged.append(left[left_index])
            left_index += 1
    merged.extend(left[left_index:])
    merged.extend(right[right_index:])
    return merged


def _extract_strand(remaining, key, reverse: bool):
    strand = [remaining.pop(0)]
    index = 0
    while index < len(remaining):
        if _fits_strand(remaining[index], strand, key, reverse):
            strand.append(remaining.pop(index))
        else:
            index += 1
    return strand


def strand_sort(sequence, key=None, reverse: bool = False):
    """Sort a mutable sequence in place using strand sort.

    Repeatedly pulls an increasing (or decreasing, if ``reverse``) strand
    out of the leftover items and merges it into the result.
    """
    if not sequence:
        return sequence
    remaining = list(sequence)
    ordered = []
    while remaining:
        strand = _extract_strand(remaining, key, reverse)
        ordered = _merge(ordered, strand, key, reverse)
    for index, item in enumerate(ordered):
        sequence[index] = item
    return sequence
