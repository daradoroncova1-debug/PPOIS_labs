from typing import Generic, TypeVar

from exceptions.DuplicateEdgeException import DuplicateEdgeException
from exceptions.DuplicateVertexException import DuplicateVertexException
from exceptions.EdgeNotFoundException import EdgeNotFoundException
from exceptions.InvalidIteratorException import InvalidIteratorException
from exceptions.VertexNotFoundException import VertexNotFoundException
from graph.BidirectionalIterator import BidirectionalIterator

T = TypeVar("T")


class DirectedGraph(Generic[T]):  # noqa: UP046

    def __init__(self):
        self._vertices: list[T] = []
        self._matrix: list[list[int]] = []

    def empty(self) -> bool:
        return not self._vertices

    def is_empty(self) -> bool:
        return self.empty()

    def clear(self):
        self._vertices = []
        self._matrix = []
        return True

    def copy(self) -> DirectedGraph[T]:
        clone: DirectedGraph[T] = DirectedGraph()
        clone._vertices = list(self._vertices)
        clone._matrix = [list(row) for row in self._matrix]
        return clone

    def assign_from(self, other: DirectedGraph[T]):
        if other is None:
            raise ValueError("Other graph must not be None")
        self._vertices = list(other._vertices)
        self._matrix = [list(row) for row in other._matrix]
        return True

    def vertex_count(self) -> int:
        return len(self._vertices)

    def edge_count(self) -> int:
        total = 0
        for row in self._matrix:
            total += sum(row)
        return total

    def has_vertex(self, vertex: T) -> bool:
        return vertex in self._vertices

    def has_edge(self, start: T, end: T) -> bool:
        try:
            start_index = self._index_of(start)
            end_index = self._index_of(end)
        except VertexNotFoundException:
            return False
        return self._matrix[start_index][end_index] == 1

    def add_vertex(self, vertex: T):
        if vertex in self._vertices:
            raise DuplicateVertexException(vertex)
        for row in self._matrix:
            row.append(0)
        self._vertices.append(vertex)
        self._matrix.append([0] * len(self._vertices))
        return True

    def add_edge(self, start: T, end: T):
        start_index = self._index_of(start)
        end_index = self._index_of(end)
        if self._matrix[start_index][end_index]:
            raise DuplicateEdgeException(start, end)
        self._matrix[start_index][end_index] = 1
        return True

    def remove_vertex(self, vertex: T):
        index = self._index_of(vertex)
        self._vertices.pop(index)
        self._matrix.pop(index)
        for row in self._matrix:
            row.pop(index)
        return True

    def remove_edge(self, start: T, end: T):
        start_index = self._index_of(start)
        end_index = self._index_of(end)
        if self._matrix[start_index][end_index] == 0:
            raise EdgeNotFoundException(start, end)
        self._matrix[start_index][end_index] = 0
        return True

    def vertex_degree(self, vertex: T) -> int:
        index = self._index_of(vertex)
        out_degree = sum(self._matrix[index])
        in_degree = sum(row[index] for row in self._matrix)
        return in_degree + out_degree

    def edge_degree(self, start: T, end: T) -> int:
        start_index = self._index_of(start)
        end_index = self._index_of(end)
        if self._matrix[start_index][end_index] == 0:
            raise EdgeNotFoundException(start, end)
        if start_index == end_index:
            return 1
        return 2

    def vertices(self, *, reverse: bool = False, const: bool = False) -> BidirectionalIterator[T]:
        return BidirectionalIterator(self._vertices, reverse=reverse, const=const)

    def reverse_vertices(self):
        return self.vertices(reverse=True)

    def const_vertices(self):
        return self.vertices(const=True)

    def edges(
        self, *, reverse: bool = False, const: bool = False
    ) -> BidirectionalIterator[tuple[T, T]]:
        return BidirectionalIterator(self._edge_values(), reverse=reverse, const=const)

    def reverse_edges(self):
        return self.edges(reverse=True)

    def const_edges(self):
        return self.edges(const=True)

    def incident_edges(
        self, vertex: T, *, reverse: bool = False, const: bool = False
    ) -> BidirectionalIterator[tuple[T, T]]:
        return BidirectionalIterator(
            self._incident_values(vertex), reverse=reverse, const=const
        )

    def reverse_incident_edges(self, vertex):
        return self.incident_edges(vertex, reverse=True)

    def const_incident_edges(self, vertex):
        return self.incident_edges(vertex, const=True)

    def adjacent_vertices(
        self, vertex: T, *, reverse: bool = False, const: bool = False
    ) -> BidirectionalIterator[T]:
        return BidirectionalIterator(
            self._adjacent_values(vertex), reverse=reverse, const=const
        )

    def reverse_adjacent_vertices(self, vertex):
        return self.adjacent_vertices(vertex, reverse=True)

    def const_adjacent_vertices(self, vertex):
        return self.adjacent_vertices(vertex, const=True)

    def remove_vertex_at(self, iterator: BidirectionalIterator[T]):
        self._require_mutable(iterator)
        return self.remove_vertex(iterator.get())

    def remove_edge_at(self, iterator: BidirectionalIterator[tuple[T, T]]):
        self._require_mutable(iterator)
        start, end = iterator.get()
        return self.remove_edge(start, end)

    def _index_of(self, vertex: T) -> int:
        for index, value in enumerate(self._vertices):
            if value == vertex:
                return index
        raise VertexNotFoundException(vertex)

    def _edge_values(self):
        items = []
        for start_index, row in enumerate(self._matrix):
            for end_index, flag in enumerate(row):
                if flag:
                    items.append((self._vertices[start_index], self._vertices[end_index]))
        return items

    def _incident_values(self, vertex: T):
        index = self._index_of(vertex)
        items = []
        seen = set()
        for end_index, flag in enumerate(self._matrix[index]):
            if flag:
                items.append((self._vertices[index], self._vertices[end_index]))
                seen.add((index, end_index))
        for start_index, row in enumerate(self._matrix):
            if row[index] and (start_index, index) not in seen:
                items.append((self._vertices[start_index], self._vertices[index]))
        return items

    def _adjacent_values(self, vertex: T):
        index = self._index_of(vertex)
        return [
            self._vertices[end_index]
            for end_index, flag in enumerate(self._matrix[index])
            if flag
        ]

    def _require_mutable(self, iterator):
        if getattr(iterator, "is_const", False):
            raise InvalidIteratorException("Cannot mutate the graph through a const iterator")

    def _compare_key(self):
        vertices = tuple(self._vertices)
        edges = tuple(self._edge_values())
        return (len(self._vertices), self.edge_count(), vertices, edges)

    def __eq__(self, other):
        if not isinstance(other, DirectedGraph):
            return NotImplemented
        return self._compare_key() == other._compare_key()

    def __ne__(self, other):
        equal = self.__eq__(other)
        if equal is NotImplemented:
            return NotImplemented
        return not equal

    def __lt__(self, other):
        if not isinstance(other, DirectedGraph):
            return NotImplemented
        return self._compare_key() < other._compare_key()

    def __le__(self, other):
        if not isinstance(other, DirectedGraph):
            return NotImplemented
        return self._compare_key() <= other._compare_key()

    def __gt__(self, other):
        if not isinstance(other, DirectedGraph):
            return NotImplemented
        return self._compare_key() > other._compare_key()

    def __ge__(self, other):
        if not isinstance(other, DirectedGraph):
            return NotImplemented
        return self._compare_key() >= other._compare_key()

    def __str__(self):
        vertex_text = ", ".join(str(vertex) for vertex in self.vertices())
        edge_text = ", ".join(f"{start}->{end}" for start, end in self.edges())
        return f"DirectedGraph(vertices=[{vertex_text}], edges=[{edge_text}])"
