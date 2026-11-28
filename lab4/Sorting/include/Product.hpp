#pragma once

#include <cstdint>
#include <iosfwd>
#include <string>

/**
 * @brief Пользовательский класс товара для демонстрации сортировки объектов.
 */
class Product {
public:
    static constexpr double kMinPrice = 0.0;
    static constexpr double kMinRating = 0.0;
    static constexpr double kMaxRating = 5.0;

    Product(uint32_t id, std::string name, double price, double rating);

    uint32_t id() const noexcept;
    const std::string& name() const noexcept;
    double price() const noexcept;
    double rating() const noexcept;

    void set_price(double new_price);
    void set_rating(double new_rating);

    static bool compare_by_price(const Product& left, const Product& right) noexcept;
    static bool compare_by_rating_desc(const Product& left, const Product& right) noexcept;
    static bool compare_by_name(const Product& left, const Product& right) noexcept;

    std::string to_string() const;

    bool operator==(const Product& other) const noexcept;
    bool operator!=(const Product& other) const noexcept;
    bool operator<(const Product& other) const noexcept;
    bool operator>(const Product& other) const noexcept;
    bool operator<=(const Product& other) const noexcept;
    bool operator>=(const Product& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& out, const Product& product);

private:
    uint32_t id_;
    std::string name_;
    double price_;
    double rating_;
};
