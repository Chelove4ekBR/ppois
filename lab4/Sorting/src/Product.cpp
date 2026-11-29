#include "Product.hpp"

#include <cmath>
#include <iomanip>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
constexpr double kComparisonEpsilon = 1e-9;
constexpr int kMoneyPrecision = 2;
constexpr int kRatingPrecision = 1;
} // namespace

Product::Product(uint32_t id, std::string name, double price, double rating)
    : id_(id), name_(std::move(name)), price_(price), rating_(rating) {
    if (id_ == 0) {
        throw std::invalid_argument("Идентификатор товара должен быть положительным.");
    }
    if (name_.empty()) {
        throw std::invalid_argument("Название товара не может быть пустым.");
    }
    set_price(price);
    set_rating(rating);
}

uint32_t Product::id() const noexcept {
    return id_;
}

const std::string& Product::name() const noexcept {
    return name_;
}

double Product::price() const noexcept {
    return price_;
}

double Product::rating() const noexcept {
    return rating_;
}

void Product::set_price(double new_price) {
    if (!std::isfinite(new_price) || new_price < kMinPrice) {
        throw std::invalid_argument("Цена должна быть конечным неотрицательным числом.");
    }
    price_ = new_price;
}

void Product::set_rating(double new_rating) {
    if (!std::isfinite(new_rating) || new_rating < kMinRating || new_rating > kMaxRating) {
        throw std::invalid_argument("Рейтинг должен находиться в диапазоне [0.0, 5.0].");
    }
    rating_ = new_rating;
}

bool Product::compare_by_price(const Product& left, const Product& right) noexcept {
    return left.price_ < right.price_;
}

bool Product::compare_by_rating_desc(const Product& left, const Product& right) noexcept {
    return left.rating_ > right.rating_;
}

bool Product::compare_by_name(const Product& left, const Product& right) noexcept {
    return left.name_ < right.name_;
}

std::string Product::to_string() const {
    std::ostringstream stream;
    stream << "#" << id_ << " " << name_ << " ("
           << std::fixed << std::setprecision(kMoneyPrecision) << price_ << " BYN, "
           << std::setprecision(kRatingPrecision) << rating_ << "/5.0)";
    return stream.str();
}

bool Product::operator==(const Product& other) const noexcept {
    const bool same_price = std::fabs(price_ - other.price_) < kComparisonEpsilon;
    const bool same_rating = std::fabs(rating_ - other.rating_) < kComparisonEpsilon;
    return id_ == other.id_ && name_ == other.name_ && same_price && same_rating;
}

bool Product::operator!=(const Product& other) const noexcept {
    return !(*this == other);
}

bool Product::operator<(const Product& other) const noexcept {
    if (std::fabs(price_ - other.price_) >= kComparisonEpsilon) {
        return price_ < other.price_;
    }
    if (std::fabs(rating_ - other.rating_) >= kComparisonEpsilon) {
        return rating_ > other.rating_;
    }
    if (name_ != other.name_) {
        return name_ < other.name_;
    }
    return id_ < other.id_;
}

bool Product::operator>(const Product& other) const noexcept {
    return other < *this;
}

bool Product::operator<=(const Product& other) const noexcept {
    return !(other < *this);
}

bool Product::operator>=(const Product& other) const noexcept {
    return !(*this < other);
}

std::ostream& operator<<(std::ostream& out, const Product& product) {
    out << product.to_string();
    return out;
}
