from sorting.cocktail_sort import cocktail_sort
from sorting.Parcel import Parcel


def test_empty_and_single():
    empty = []
    assert cocktail_sort(empty) == []
    one = [7]
    assert cocktail_sort(one) == [7]


def test_numbers_and_reverse():
    data = [5, 1, 4, 2, 8, 0]
    cocktail_sort(data)
    assert data == [0, 1, 2, 4, 5, 8]
    cocktail_sort(data, reverse=True)
    assert data == [8, 5, 4, 2, 1, 0]


def test_already_sorted_and_duplicates():
    data = [1, 2, 3]
    cocktail_sort(data)
    assert data == [1, 2, 3]
    mixed = [3, 1, 3, 2, 1]
    cocktail_sort(mixed)
    assert mixed == [1, 1, 2, 3, 3]


def test_strings():
    words = ["pear", "apple", "fig"]
    cocktail_sort(words)
    assert words == ["apple", "fig", "pear"]


def test_parcels_by_natural_order(parcels):
    cocktail_sort(parcels)
    assert [p.weight for p in parcels] == [4, 9, 12]
    assert parcels[0].destination == "Kaunas"


def test_key_function():
    words = ["bbb", "a", "cccc"]
    cocktail_sort(words, key=len)
    assert words == ["a", "bbb", "cccc"]
    items = [Parcel("Z", 3), Parcel("A", 3)]
    cocktail_sort(items)
    assert items[0].destination == "A"
