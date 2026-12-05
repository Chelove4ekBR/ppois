#include <functional>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include <catch2/catch_test_macros.hpp>

#include "Product.hpp"
#include "SortAlgorithms.hpp"

TEST_CASE("Product validation, getters, mutators and operators", "[product]") {
    Product item(1, "Keyboard", 150.0, 4.7);
    CHECK(item.id() == 1);
    CHECK(item.name() == "Keyboard");
    CHECK(item.price() == 150.0);
    CHECK(item.rating() == 4.7);

    item.set_price(199.5);
    item.set_rating(4.9);
    CHECK(item.price() == 199.5);
    CHECK(item.rating() == 4.9);

    std::ostringstream stream;
    stream << item;
    CHECK(stream.str() == item.to_string());
    CHECK(item.to_string().find("#1 Keyboard") != std::string::npos);

    CHECK_THROWS_AS(Product(0, "Bad", 10.0, 4.0), std::invalid_argument);
    CHECK_THROWS_AS(Product(1, "", 10.0, 4.0), std::invalid_argument);
    CHECK_THROWS_AS(Product(1, "Bad", -1.0, 4.0), std::invalid_argument);
    CHECK_THROWS_AS(Product(1, "Bad", std::numeric_limits<double>::infinity(), 4.0),
                    std::invalid_argument);
    CHECK_THROWS_AS(Product(1, "Bad", 10.0, -0.1), std::invalid_argument);
    CHECK_THROWS_AS(Product(1, "Bad", 10.0, 5.1), std::invalid_argument);
    CHECK_THROWS_AS(item.set_price(-5.0), std::invalid_argument);
    CHECK_THROWS_AS(item.set_rating(6.0), std::invalid_argument);
}

TEST_CASE("Product comparison operators and static comparators", "[product]") {
    Product cheap_high(1, "Alpha", 10.0, 5.0);
    Product cheap_low(2, "Beta", 10.0, 3.0);
    Product cheap_beta(3, "Beta", 10.0, 5.0);
    Product cheap_alpha_id(4, "Alpha", 10.0, 5.0);
    Product expensive(5, "Gamma", 50.0, 4.0);
    Product exact_copy(1, "Alpha", 10.0, 5.0);

    CHECK(cheap_high == exact_copy);
    CHECK(cheap_high != cheap_low);
    CHECK(cheap_high < expensive);
    CHECK(cheap_high < cheap_low);
    CHECK(cheap_high < cheap_beta);
    CHECK(cheap_high < cheap_alpha_id);
    CHECK(expensive > cheap_high);
    CHECK(cheap_high <= exact_copy);
    CHECK(cheap_high >= exact_copy);

    CHECK(Product::compare_by_price(cheap_high, expensive));
    CHECK_FALSE(Product::compare_by_price(expensive, cheap_high));
    CHECK(Product::compare_by_rating_desc(cheap_high, cheap_low));
    CHECK(Product::compare_by_name(cheap_high, cheap_low));
}

TEST_CASE("Merge sort handles vectors, arrays, pointers, iterators and edge cases", "[sorting][merge]") {
    SECTION("Empty and single-element ranges") {
        std::vector<int> empty_vec;
        merge_sort(empty_vec);
        CHECK(empty_vec.empty());
        CHECK(check_sorted(empty_vec));

        std::vector<int> single_vec{42};
        merge_sort(single_vec);
        CHECK(single_vec == std::vector<int>{42});
        CHECK(check_sorted(single_vec));

        int* null_arr = nullptr;
        merge_sort(null_arr, 0);
        CHECK(check_sorted(null_arr, 0));
    }

    SECTION("Built-in types with ascending and descending comparators") {
        std::vector<int> numbers{9, -3, 14, 0, 9, 2, -8, 5};
        CHECK_FALSE(check_sorted(numbers));

        merge_sort(numbers);
        CHECK(check_sorted(numbers));
        CHECK(numbers == std::vector<int>{-8, -3, 0, 2, 5, 9, 9, 14});

        merge_sort(numbers, std::greater<>{});
        CHECK(check_sorted(numbers, std::greater<>{}));
        CHECK(numbers == std::vector<int>{14, 9, 9, 5, 2, 0, -3, -8});
    }

    SECTION("Static C-array and pointer-with-size overloads") {
        int static_array[] = {5, 1, 4, 2, 8, 3};
        CHECK_FALSE(check_sorted(static_array));
        merge_sort(static_array);
        CHECK(check_sorted(static_array));

        double dynamic_array[] = {3.5, 1.2, 4.8, 0.4};
        merge_sort(dynamic_array, 4);
        CHECK(check_sorted(dynamic_array, 4));
    }

    SECTION("Strings and array slice sorting") {
        std::vector<std::string> words{"delta", "alpha", "charlie", "bravo"};
        merge_sort(words.data() + 1, words.size() - 1);
        CHECK(words == std::vector<std::string>{"delta", "alpha", "bravo", "charlie"});
    }

    SECTION("Merge sort stability on custom Product objects") {
        std::vector<Product> products{
            Product(3, "Third", 100.0, 4.0),
            Product(1, "First", 50.0, 4.5),
            Product(2, "Second", 100.0, 4.9),
            Product(4, "Fourth", 100.0, 3.5),
        };

        merge_sort(products, Product::compare_by_price);
        REQUIRE(check_sorted(products, Product::compare_by_price));
        CHECK(products[0].id() == 1);
        CHECK(products[1].id() == 3);
        CHECK(products[2].id() == 2);
        CHECK(products[3].id() == 4);
    }

    SECTION("Invalid arguments throw std::invalid_argument") {
        int* null_ptr = nullptr;
        CHECK_THROWS_AS(merge_sort(null_ptr, 3), std::invalid_argument);
        CHECK_THROWS_AS(check_sorted(null_ptr, 3), std::invalid_argument);
    }
}

TEST_CASE("Bozo sort handles vectors, arrays, pointers and custom objects", "[sorting][bozo]") {
    SECTION("Empty, equal and single-element ranges") {
        std::vector<int> empty_vec;
        bozo_sort(empty_vec);
        CHECK(empty_vec.empty());

        std::vector<int> equal_vec{7, 7, 7, 7};
        bozo_sort(equal_vec);
        CHECK(check_sorted(equal_vec));

        int* null_arr = nullptr;
        bozo_sort(null_arr, 0);
    }

    SECTION("Vector, static C-array and pointer-with-size") {
        std::vector<int> values{4, 1, 5, 2, 3};
        bozo_sort(values);
        CHECK(check_sorted(values));
        CHECK(values == std::vector<int>{1, 2, 3, 4, 5});

        int static_array[] = {10, 3, 7, 1};
        bozo_sort(static_array);
        CHECK(check_sorted(static_array));

        int ptr_array[] = {2, 9, 4, 6};
        bozo_sort(ptr_array, 4, std::greater<>{});
        CHECK(check_sorted(ptr_array, 4, std::greater<>{}));
    }

    SECTION("Bozo sort on custom Product objects") {
        std::vector<Product> products{
            Product(1, "Desk", 300.0, 4.2),
            Product(2, "Chair", 120.0, 4.8),
            Product(3, "Lamp", 45.0, 4.6),
            Product(4, "Stand", 80.0, 4.1),
        };
        bozo_sort(products);
        CHECK(check_sorted(products));
        CHECK(products[0].id() == 3);
        CHECK(products[3].id() == 1);
    }

    SECTION("Invalid arguments throw std::invalid_argument") {
        int* null_ptr = nullptr;
        CHECK_THROWS_AS(bozo_sort(null_ptr, 2), std::invalid_argument);
    }
}
