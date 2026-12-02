#include <cstddef>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Product.hpp"
#include "SortAlgorithms.hpp"

namespace
{

    constexpr std::size_t kMaxSafeBozoSize = 8;
    constexpr int kExitOption = 0;

    struct SortingCliState
    {
        std::vector<int> numbers{42, 7, 19, 3, 25, 11};
        std::vector<Product> catalog{
            Product(101, "Laptop", 2499.99, 4.8),
            Product(102, "Mouse", 49.50, 4.5),
            Product(103, "Keyboard", 189.00, 4.9),
            Product(104, "Monitor", 899.00, 4.7),
            Product(105, "Headset", 189.00, 4.3),
        };
    };

    std::string prompt_line(const std::string &label)
    {
        std::cout << label << ": ";
        std::string line;
        std::getline(std::cin, line);
        return line;
    }

    int prompt_int(const std::string &label, int fallback = -1)
    {
        const std::string input = prompt_line(label);
        if (input.empty())
        {
            return fallback;
        }
        try
        {
            return std::stoi(input);
        }
        catch (...)
        {
            return fallback;
        }
    }

    double prompt_double(const std::string &label, double fallback = 0.0)
    {
        const std::string input = prompt_line(label);
        if (input.empty())
        {
            return fallback;
        }
        try
        {
            return std::stod(input);
        }
        catch (...)
        {
            return fallback;
        }
    }

    void print_int_array(const std::string &title, const int *values, std::size_t size)
    {
        std::cout << title << ": [";
        for (std::size_t index = 0; index < size; ++index)
        {
            if (index > 0)
            {
                std::cout << ", ";
            }
            std::cout << values[index];
        }
        std::cout << "]\n";
    }

    void print_products(const std::string &title, const std::vector<Product> &products)
    {
        std::cout << "\n"
                  << title << " (" << products.size() << "):\n";
        for (const auto &item : products)
        {
            std::cout << "  - " << item << "\n";
        }
    }

    void handle_set_numbers(SortingCliState &state)
    {
        const std::string line = prompt_line("Введите целые числа через пробел");
        std::istringstream stream(line);
        std::vector<int> parsed;
        int value = 0;
        while (stream >> value)
        {
            parsed.push_back(value);
        }
        if (parsed.empty())
        {
            std::cout << "Список не изменён.\n";
            return;
        }
        state.numbers = std::move(parsed);
        print_int_array("Текущий набор чисел", state.numbers.data(), state.numbers.size());
    }

    void handle_sort_numbers_merge(SortingCliState &state)
    {
        const int order = prompt_int("Порядок: 1 - по возрастанию, 2 - по убыванию", 1);
        if (order == 2)
        {
            merge_sort(state.numbers, std::greater<>{});
        }
        else
        {
            merge_sort(state.numbers);
        }
        print_int_array("После Merge sort", state.numbers.data(), state.numbers.size());
    }

    void handle_sort_numbers_bozo(SortingCliState &state)
    {
        if (state.numbers.size() > kMaxSafeBozoSize)
        {
            std::cout << "Для > 8 элементов Bozo sort слишком медленный.\n";
            return;
        }
        const int order = prompt_int("Порядок: 1 - по возрастанию, 2 - по убыванию", 1);
        if (order == 2)
        {
            bozo_sort(state.numbers, std::greater<>{});
        }
        else
        {
            bozo_sort(state.numbers);
        }
        print_int_array("После Bozo sort", state.numbers.data(), state.numbers.size());
    }

    void handle_sort_c_array_demo()
    {
        int raw_array[] = {9, 2, 7, 1, 5};
        constexpr std::size_t kArraySize = sizeof(raw_array) / sizeof(raw_array[0]);
        print_int_array("Исходный массив", raw_array, kArraySize);

        merge_sort(raw_array);
        print_int_array("После merge_sort(array)", raw_array, kArraySize);

        bozo_sort(raw_array, kArraySize, std::greater<>{});
        print_int_array("После bozo_sort(array, size, greater)", raw_array, kArraySize);
    }

    void handle_sort_products(SortingCliState &state)
    {
        std::cout << "Критерий сортировки товаров:\n"
                  << "  1. Merge sort по возрастанию цены\n"
                  << "  2. Merge sort по убыванию рейтинга\n"
                  << "  3. Merge sort по названию\n"
                  << "  4. Bozo sort по умолчанию\n";
        const int mode = prompt_int("Выберите режим (1-4)", 1);
        if (mode == 2)
        {
            merge_sort(state.catalog, Product::compare_by_rating_desc);
        }
        else if (mode == 3)
        {
            merge_sort(state.catalog, Product::compare_by_name);
        }
        else if (mode == 4)
        {
            if (state.catalog.size() > kMaxSafeBozoSize)
            {
                std::cout << "Слишком много товаров для Bozo sort.\n";
                return;
            }
            bozo_sort(state.catalog);
        }
        else
        {
            merge_sort(state.catalog, Product::compare_by_price);
        }
        print_products("Отсортированный каталог товаров", state.catalog);
    }

    void handle_add_product(SortingCliState &state)
    {
        const int raw_id = prompt_int("ID товара (> 0)", 106);
        if (raw_id <= 0)
        {
            std::cout << "ID должен быть положительным.\n";
            return;
        }
        const std::string name = prompt_line("Название товара");
        const double price = prompt_double("Цена (BYN)", 99.9);
        const double rating = prompt_double("Рейтинг (0.0 - 5.0)", 4.5);

        Product created(static_cast<uint32_t>(raw_id), name, price, rating);
        state.catalog.push_back(created);
        print_products("Товар добавлен", state.catalog);
    }

    void print_menu()
    {
        std::cout << "1. Показать числа и каталог товаров\n"
                  << "2. Ввести новый набор чисел\n"
                  << "3. Отсортировать числа (Merge sort)\n"
                  << "4. Отсортировать числа (Bozo sort)\n"
                  << "5. Сортировка статического массива\n"
                  << "6. Отсортировать каталог товаров (Product)\n"
                  << "7. Добавить товар в каталог\n"
                  << "0. Выход\n";
    }

} // namespace

int main()
{
    SortingCliState state;

    while (true)
    {
        print_menu();
        const int choice = prompt_int("Выберите действие", kExitOption);
        if (choice == kExitOption)
        {
            break;
        }
        try
        {
            if (choice == 1)
            {
                print_int_array("Числа", state.numbers.data(), state.numbers.size());
                print_products("Каталог товаров", state.catalog);
            }
            else if (choice == 2)
            {
                handle_set_numbers(state);
            }
            else if (choice == 3)
            {
                handle_sort_numbers_merge(state);
            }
            else if (choice == 4)
            {
                handle_sort_numbers_bozo(state);
            }
            else if (choice == 5)
            {
                handle_sort_c_array_demo();
            }
            else if (choice == 6)
            {
                handle_sort_products(state);
            }
            else if (choice == 7)
            {
                handle_add_product(state);
            }
            else
            {
                std::cout << "Неизвестный пункт меню.\n";
            }
        }
        catch (const std::exception &ex)
        {
            std::cout << "Ошибка: " << ex.what() << "\n";
        }
    }

    return 0;
}
