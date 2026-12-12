from graph.DirectedGraph import DirectedGraph
from sorting.cocktail_sort import cocktail_sort
from sorting.Parcel import Parcel
from sorting.strand_sort import strand_sort


def scenario_cocktail_numbers():
    data = [5, 1, 4, 2, 8, 0]
    print(f"  Исходный список:         {data}")
    cocktail_sort(data)
    print(f"  Отсортированный список:  {data}")


def scenario_cocktail_parcels():
    parcels = [Parcel("Минск", 12), Parcel("Гродно", 4), Parcel("Брест", 9)]
    print(f"  Исходные посылки:        {parcels}")
    cocktail_sort(parcels)
    print(f"  По весу и направлению:   {parcels}")


def scenario_strand_numbers():
    data = [170, 45, 75, 90, 802, 24, 2, 66]
    print(f"  Исходный список:         {data}")
    strand_sort(data)
    print(f"  Отсортированный список:  {data}")


def scenario_strand_parcels():
    parcels = [Parcel("Минск", 12), Parcel("Гродно", 4), Parcel("Брест", 9)]
    print(f"  Исходные посылки:        {parcels}")
    strand_sort(parcels, key=lambda parcel: parcel.weight)
    print(f"  Отсортировано по весу:   {parcels}")


def _demo_graph():
    graph = DirectedGraph[str]()
    graph.add_vertex("Минск")
    graph.add_vertex("Гродно")
    graph.add_vertex("Брест")
    graph.add_edge("Минск", "Гродно")
    graph.add_edge("Гродно", "Брест")
    return graph


def scenario_graph_build():
    graph = _demo_graph()
    print(f"  Граф:                              {graph}")
    print(f"  Количество вершин:                 {graph.vertex_count()}")
    print(f"  Количество рёбер:                  {graph.edge_count()}")
    print(f"  Степень вершины «Гродно»:          {graph.vertex_degree('Гродно')}")
    print(f"  Степень ребра «Минск -> Гродно»:   {graph.edge_degree('Минск', 'Гродно')}")
    print(f"  Есть ли обратное ребро «Гродно -> Минск»: {graph.has_edge('Гродно', 'Минск')}")


def scenario_graph_iterators():
    graph = _demo_graph()
    print(f"  Все вершины:                       {list(graph.vertices())}")
    print(f"  Вершины в обратном порядке:        {list(graph.reverse_vertices())}")
    print(f"  Все рёбра:                         {list(graph.edges())}")
    print(f"  Смежные вершины для «Гродно»:      {list(graph.adjacent_vertices('Гродно'))}")
    print(f"  Инцидентные рёбра для «Гродно»:    {list(graph.incident_edges('Гродно'))}")


def scenario_graph_erase():
    graph = _demo_graph()
    it = graph.vertices()
    it.next()
    graph.remove_vertex_at(it)
    print(f"  После удаления первой вершины:     {graph}")
    clone = graph.copy()
    print(f"  Копия совпадает с оригиналом:      {clone == graph}")


def scenario_graph_compare():
    left = _demo_graph()
    right = left.copy()
    right.add_vertex("Витебск")
    print(f"  Графы равны (left == right):       {left == right}")
    print(f"  Первый меньше второго (left < right): {left < right}")


MENU = """

   СОРТИРОВКА И ОРИЕНТИРОВАННЫЙ ГРАФ
   1. Шейкерная сортировка (Cocktail sort) чисел
   2. Шейкерная сортировка посылок
   3. Нитевидная сортировка (Strand sort) чисел
   4. Нитевидная сортировка посылок по весу
   5. Построение графа и базовые операции
   6. Обход графа итераторами
   7. Удаление вершины по итератору
   8. Копирование и сравнение графов
   0. Выход
"""

SCENARIOS = {
    "1": scenario_cocktail_numbers,
    "2": scenario_cocktail_parcels,
    "3": scenario_strand_numbers,
    "4": scenario_strand_parcels,
    "5": scenario_graph_build,
    "6": scenario_graph_iterators,
    "7": scenario_graph_erase,
    "8": scenario_graph_compare,
}


def main():
    while True:
        print(MENU)
        choice = input("Выберите пункт меню: ").strip()
        if choice == "0":
            print("Работа программы завершена.")
            return
        action = SCENARIOS.get(choice)
        if action is None:
            print("Неверный пункт меню. Попробуйте ещё раз.")
            continue
        try:
            action()
        except Exception as error:
            print(f"  ✗ Ошибка выполнения: {error}")


if __name__ == "__main__":
    main()