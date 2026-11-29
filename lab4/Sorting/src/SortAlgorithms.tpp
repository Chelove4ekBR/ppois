#pragma once

#include <random>
#include <stdexcept>
#include <utility>

namespace sorting_detail {

constexpr std::size_t kMinElementsToSort = 2;
constexpr std::size_t kHalfDivisor = 2;

template <typename T, typename Compare>
void merge_halves(T* data, std::size_t left, std::size_t mid, std::size_t right, Compare comp) {
    std::vector<T> merged;
    merged.reserve(right - left);

    std::size_t left_index = left;
    std::size_t right_index = mid;
    while (left_index < mid && right_index < right) {
        if (comp(data[right_index], data[left_index])) {
            merged.push_back(data[right_index++]);
        } else {
            merged.push_back(data[left_index++]);
        }
    }

    while (left_index < mid) {
        merged.push_back(data[left_index++]);
    }
    while (right_index < right) {
        merged.push_back(data[right_index++]);
    }

    for (std::size_t offset = 0; offset < merged.size(); ++offset) {
        data[left + offset] = std::move(merged[offset]);
    }
}

template <typename T, typename Compare>
void merge_sort_range(T* data, std::size_t left, std::size_t right, Compare comp) {
    if (right - left < kMinElementsToSort) {
        return;
    }

    const std::size_t mid = left + (right - left) / kHalfDivisor;
    merge_sort_range(data, left, mid, comp);
    merge_sort_range(data, mid, right, comp);
    merge_halves(data, left, mid, right, comp);
}

} // namespace sorting_detail

template <typename T, typename Compare>
bool check_sorted(const T* items, std::size_t size, Compare comp) {
    if (items == nullptr && size > 0) {
        throw std::invalid_argument("Передан нулевой указатель при ненулевом размере.");
    }
    for (std::size_t index = 1; index < size; ++index) {
        if (comp(items[index], items[index - 1])) {
            return false;
        }
    }
    return true;
}

template <typename T, typename Compare>
bool check_sorted(const std::vector<T>& items, Compare comp) {
    return check_sorted(items.data(), items.size(), comp);
}

template <typename T, std::size_t Size>
bool check_sorted(const T (&items)[Size]) {
    return check_sorted(items, Size);
}

template <typename T, typename Compare>
void merge_sort(T* items, std::size_t size, Compare comp) {
    if (items == nullptr && size > 0) {
        throw std::invalid_argument("Передан нулевой указатель при ненулевом размере.");
    }
    if (size < sorting_detail::kMinElementsToSort) {
        return;
    }
    sorting_detail::merge_sort_range(items, 0, size, comp);
}

template <typename T, typename Compare>
void merge_sort(std::vector<T>& items, Compare comp) {
    merge_sort(items.data(), items.size(), comp);
}

template <typename T, std::size_t Size>
void merge_sort(T (&items)[Size]) {
    merge_sort(items, Size);
}

template <typename T, typename Compare>
void bozo_sort(T* items, std::size_t size, Compare comp) {
    if (items == nullptr && size > 0) {
        throw std::invalid_argument("Передан нулевой указатель при ненулевом размере.");
    }
    if (size < sorting_detail::kMinElementsToSort) {
        return;
    }

    std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<std::size_t> dist(0, size - 1);

    while (!check_sorted(items, size, comp)) {
        std::swap(items[dist(generator)], items[dist(generator)]);
    }
}

template <typename T, typename Compare>
void bozo_sort(std::vector<T>& items, Compare comp) {
    bozo_sort(items.data(), items.size(), comp);
}

template <typename T, std::size_t Size>
void bozo_sort(T (&items)[Size]) {
    bozo_sort(items, Size);
}
