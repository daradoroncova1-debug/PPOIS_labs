from sorting.Parcel import Parcel
from sorting.strand_sort import strand_sort


def test_empty_and_single():
    empty = []
    assert strand_sort(empty) == []
    one = [7]
    assert strand_sort(one) == [7]


def test_numbers_and_reverse():
    data = [5, 1, 4, 2, 8, 0]
    strand_sort(data)
    assert data == [0, 1, 2, 4, 5, 8]
    strand_sort(data, reverse=True)
    assert data == [8, 5, 4, 2, 1, 0]


def test_already_increasing_strand():
    data = [1, 3, 5, 8]
    strand_sort(data)
    assert data == [1, 3, 5, 8]


def test_duplicates():
    mixed = [3, 1, 3, 2, 1]
    strand_sort(mixed)
    assert mixed == [1, 1, 2, 3, 3]


def test_strings():
    words = ["pear", "apple", "fig"]
    strand_sort(words)
    assert words == ["apple", "fig", "pear"]


def test_parcels_by_natural_order(parcels):
    strand_sort(parcels)
    assert [p.weight for p in parcels] == [4, 9, 12]


def test_key_function():
    words = ["bbb", "a", "cccc"]
    strand_sort(words, key=len)
    assert words == ["a", "bbb", "cccc"]
    items = [Parcel("Z", 3), Parcel("A", 3)]
    strand_sort(items)
    assert items[0].destination == "A"
