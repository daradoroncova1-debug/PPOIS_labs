import pytest

from graph.DirectedGraph import DirectedGraph
from sorting.Parcel import Parcel


@pytest.fixture
def parcels():
    return [
        Parcel("Vilnius", 12),
        Parcel("Kaunas", 4),
        Parcel("Klaipeda", 9),
    ]


@pytest.fixture
def triangle():
    graph = DirectedGraph()
    graph.add_vertex("A")
    graph.add_vertex("B")
    graph.add_vertex("C")
    graph.add_edge("A", "B")
    graph.add_edge("B", "C")
    graph.add_edge("C", "A")
    return graph
