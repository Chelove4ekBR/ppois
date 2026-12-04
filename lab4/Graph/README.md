# Laboratory Work №4. Generic Programming — Directed Graph
**Variant 10 (2.1.10):** Directed Graph (Orthogonal Adjacency List)

## Overview

`DirectedGraph<T>` is a generic STL-compatible container implementing a simple directed graph (unique vertex values, no parallel edges, self-loops allowed) backed by an **orthogonal adjacency list**:

- `vertices_` (`std::list<VertexNode>`) — list of all vertices; each `VertexNode` holds `value`, `out_edges` (row), and `in_edges` (column).
- `edges_` (`std::list<EdgeNode>`) — list of all edges; each `EdgeNode` holds `from`, `to`, `value` (`std::pair<T, T>`), and `list_pos` (self-iterator in `edges_` for `O(1)` removal).

Internal node representations are encapsulated in `private`; external access is provided exclusively via container methods and bidirectional STL iterators.

## Container Interface

| Category | Methods / Operators | Complexity |
|---|---|---|
| Lifecycle | default, copy & move constructors, destructor, copy & move `operator=` | O(V + E) copy / O(1) move |
| Capacity | `empty`, `vertex_count`, `edge_count`, `clear` | O(1) / O(V + E) for `clear` |
| Queries | `has_vertex`, `has_edge`, `find_vertex`, `find_edge` | O(V) / O(V + out_deg) |
| Degrees | `out_degree`, `in_degree`, `vertex_degree`, `edge_degree` | O(V) lookup + O(1) degree |
| Modifiers | `add_vertex`, `add_edge`, `remove_vertex` (by value & iterator), `remove_edge` (by endpoints & iterator) | O(V) / O(deg²) for vertex removal |
| Comparisons | `==`, `!=`, `<`, `>`, `<=`, `>=` | O(V² + E) / O(V log V + E log E) |
| Text Output | `to_string`, `operator<<` (implemented via `std::for_each` and iterators) | O(V + E) |

### Iterators

All iterators satisfy `std::bidirectional_iterator_tag`, provide read-only (`const`) element access, and support forward, constant, reverse, and constant-reverse variants (`begin`/`end`, `cbegin`/`cend`, `rbegin`/`rend`, `crbegin`/`crend`).

| Iterator Family | Type Alias | Value Type | Implementation |
|---|---|---|---|
| Vertices | `iterator`, `const_iterator`, `reverse_iterator`, `const_reverse_iterator` | `const T&` | `ListIterator<VertexNode, T>` |
| Edges | `edge_iterator`, `const_edge_iterator`, `reverse_edge_iterator`, `const_reverse_edge_iterator` | `const std::pair<T, T>&` | `ListIterator<EdgeNode, std::pair<T, T>>` |
| Incident Edges | `incident_edge_iterator`, `const_incident_edge_iterator`, `reverse_incident_edge_iterator`, `const_reverse_incident_edge_iterator` | `const std::pair<T, T>&` | `IncidentIterator<std::pair<T, T>, false>` |
| Adjacent Vertices | `adjacent_vertex_iterator`, `const_adjacent_vertex_iterator`, `reverse_adjacent_vertex_iterator`, `const_reverse_adjacent_vertex_iterator` | `const T&` | `IncidentIterator<T, true>` |

### Exceptions

- `std::invalid_argument` — duplicate vertex (`add_vertex`) or duplicate edge (`add_edge`).
- `std::out_of_range` — missing vertex or edge, invalid/foreign iterator passed to `remove_vertex`/`remove_edge`, dereferencing or stepping an iterator past its bounds.

### Project Structure

```text
Graph/
├── include/
│   └── DirectedGraph.hpp
├── src/
│   └── DirectedGraph.tpp
├── cli/
│   └── main.cpp
├── tests/
│   └── test_graph.cpp
└── CMakeLists.txt
```

### Build, Test and Coverage

```bash
cmake -B build
cmake --build build
./build/graph_cli
./build/graph_tests
gcovr --root . --filter 'src/' --filter 'include/'
```

### Final Statistics

| Indicator | Value |
|---|---|
| Container Template | `DirectedGraph<T>` |
| Internal Node Structs | 2 (`VertexNode`, `EdgeNode`) |
| Iterator Templates | 2 (`ListIterator`, `IncidentIterator`) |
| Iterator Type Aliases | 16 (4 families × 4 variants) |
| Iterator Accessor Methods | 32 |
| Unit Tests | 6 test cases (157 assertions) |
| Code Coverage | 99.7% (366 / 367 lines) |
