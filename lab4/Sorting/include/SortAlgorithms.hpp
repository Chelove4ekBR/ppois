#pragma once

#include <cstddef>
#include <functional>
#include <vector>

/**
 * @brief Проверяет, отсортирован ли массив [items, items + size) согласно компаратору comp.
 */
template <typename T, typename Compare = std::less<>>
bool check_sorted(const T* items, std::size_t size, Compare comp = Compare{});

template <typename T, typename Compare = std::less<>>
bool check_sorted(const std::vector<T>& items, Compare comp = Compare{});

template <typename T, std::size_t Size>
bool check_sorted(const T (&items)[Size]);

/**
 * @brief Сортировка слиянием (Merge sort) для массива.
 */
template <typename T, typename Compare = std::less<>>
void merge_sort(T* items, std::size_t size, Compare comp = Compare{});

template <typename T, typename Compare = std::less<>>
void merge_sort(std::vector<T>& items, Compare comp = Compare{});

template <typename T, std::size_t Size>
void merge_sort(T (&items)[Size]);

/**
 * @brief Случайная сортировка (Bozo sort) для массива.
 */
template <typename T, typename Compare = std::less<>>
void bozo_sort(T* items, std::size_t size, Compare comp = Compare{});

template <typename T, typename Compare = std::less<>>
void bozo_sort(std::vector<T>& items, Compare comp = Compare{});

template <typename T, std::size_t Size>
void bozo_sort(T (&items)[Size]);

#include "../src/SortAlgorithms.tpp"
