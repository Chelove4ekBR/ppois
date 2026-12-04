# Laboratory Work №4. Generic Programming — Sorting
**Variant 10:** Merge Sort, Bozo Sort

## Components

| Component | Description | Supported Containers / Types |
|---|---|---|
| `merge_sort` | Stable divide-and-conquer sorting algorithm | `T*` + `size`, `std::vector<T>`, `T (&)[Size]`; custom `Compare` (default `std::less<>`) |
| `bozo_sort` | Randomized swap-based sorting algorithm | `T*` + `size`, `std::vector<T>`, `T (&)[Size]`; custom `Compare` (default `std::less<>`) |
| `check_sorted` | Linear sortedness check according to comparator | `const T*` + `size`, `const std::vector<T>`, `const T (&)[Size]`; custom `Compare` |
| `Product` | Custom domain class (`id`, `name`, `price`, `rating`) | Built-in `operator<`..`>=`, `==`/`!=`, `operator<<`, and static comparators |

### Algorithm Complexity

| Algorithm | Best | Average | Worst | Extra Memory | Stable |
|---|---|---|---|---|---|
| `merge_sort` | Θ(n log n) | Θ(n log n) | Θ(n log n) | Θ(n) | Yes |
| `bozo_sort` | O(n) | O(n · n!) | Unbounded | O(1) | No |
| `check_sorted` | O(1) | O(n) | O(n) | O(1) | — |

### Custom Class Summary

| Class | Fields | Methods / Operators | Comparators |
|---|---|---|---|
| `Product` | 4 (`id_`, `name_`, `price_`, `rating_`) | 18 (constructor, 4 getters, 2 setters, 3 comparators, `to_string`, 6 relational operators, `operator<<`) | `compare_by_price`, `compare_by_rating_desc`, `compare_by_name`, `operator<` |

### Exceptions

- `std::invalid_argument` — thrown on:
  - null pointer passed with non-zero size (`merge_sort`, `bozo_sort`, `check_sorted`);
  - invalid `Product` fields (`id == 0`, empty `name`, negative or non-finite `price`, `rating` outside `[0.0, 5.0]`).

### Project Structure

```text
Sorting/
├── include/
│   ├── Product.hpp
│   └── SortAlgorithms.hpp
├── src/
│   ├── Product.cpp
│   └── SortAlgorithms.tpp
├── cli/
│   └── main.cpp
├── tests/
│   └── test_sorting.cpp
└── CMakeLists.txt
```

### Build, Test and Coverage

```bash
cmake -B build
cmake --build build
./build/sorting_cli
./build/sorting_tests
gcovr --root . --filter 'src/' --filter 'include/'
```

### Final Statistics

| Indicator | Value |
|---|---|
| Sorting Algorithms | 2 (`merge_sort`, `bozo_sort`) |
| Template Overloads | 9 (3 per function: pointer+size, `std::vector`, static array) |
| Custom Classes | 1 (`Product`) |
| Unit Tests | 4 test cases (60 assertions) |
| Code Coverage | 100% (124 / 124 lines) |
