import pytest

from sorting.Parcel import Parcel


def test_properties_and_compare():
    light = Parcel("Kaunas", 4)
    heavy = Parcel("Vilnius", 12)
    also_light = Parcel("Klaipeda", 4)
    assert light.destination == "Kaunas"
    assert light.weight == 4
    assert light == Parcel("Kaunas", 4)
    assert light < heavy
    assert light < also_light
    assert "Kaunas" in repr(light)
    assert light.__eq__("x") is NotImplemented
    assert light.__lt__("x") is NotImplemented


def test_validation():
    with pytest.raises(ValueError):
        Parcel("", 4)
    with pytest.raises(ValueError):
        Parcel("Kaunas", 0)
    with pytest.raises(ValueError):
        Parcel("Kaunas", -1)
