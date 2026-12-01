#include <algorithm>
#include <iostream>
#include <string>
#include <utility>

#include "DirectedGraph.hpp"

namespace
{

    constexpr int kExitOption = 0;

    struct GraphCliState
    {
        DirectedGraph<std::string> primary_graph;
        DirectedGraph<std::string> secondary_graph;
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

    void populate_demo_graphs(GraphCliState &state)
    {
        state.primary_graph.clear();
        state.primary_graph.add_vertex("Minsk");
        state.primary_graph.add_vertex("Moscow");
        state.primary_graph.add_vertex("Warsaw");
        state.primary_graph.add_vertex("Berlin");
        state.primary_graph.add_vertex("Vilnius");

        state.primary_graph.add_edge("Minsk", "Moscow");
        state.primary_graph.add_edge("Minsk", "Warsaw");
        state.primary_graph.add_edge("Warsaw", "Berlin");
        state.primary_graph.add_edge("Berlin", "Minsk");
        state.primary_graph.add_edge("Minsk", "Vilnius");
        state.primary_graph.add_edge("Vilnius", "Warsaw");

        state.secondary_graph = state.primary_graph;
    }

    void handle_print_graph(const DirectedGraph<std::string> &graph)
    {
        std::cout << "\n"
                  << graph << "\n";
        std::cout << "Пустой: " << (graph.empty() ? "Да" : "Нет")
                  << " | Вершин: " << graph.vertex_count()
                  << " | Рёбер: " << graph.edge_count() << "\n";
    }

    void handle_add_vertex(GraphCliState &state)
    {
        const std::string vertex = prompt_line("Имя новой вершины");
        if (vertex.empty())
        {
            std::cout << "Имя вершины не может быть пустым.\n";
            return;
        }
        state.primary_graph.add_vertex(vertex);
        std::cout << "Вершина '" << vertex << "' добавлена.\n";
    }

    void handle_remove_vertex(GraphCliState &state)
    {
        const std::string vertex = prompt_line("Имя вершины для удаления");
        const int mode = prompt_int("1 - по значению, 2 - по итератору", 1);
        if (mode == 2)
        {
            state.primary_graph.remove_vertex(state.primary_graph.find_vertex(vertex));
        }
        else
        {
            state.primary_graph.remove_vertex(vertex);
        }
        std::cout << "Вершина '" << vertex << "' удалена.\n";
    }

    void handle_add_edge(GraphCliState &state)
    {
        const std::string source = prompt_line("Вершина-источник");
        const std::string target = prompt_line("Вершина-приёмник");
        state.primary_graph.add_edge(source, target);
        std::cout << "Ребро '" << source << " -> " << target << "' добавлено.\n";
    }

    void handle_remove_edge(GraphCliState &state)
    {
        const std::string source = prompt_line("Вершина-источник");
        const std::string target = prompt_line("Вершина-приёмник");
        const int mode = prompt_int("1 - по вершинам, 2 - по итератору", 1);
        if (mode == 2)
        {
            state.primary_graph.remove_edge(state.primary_graph.find_edge(source, target));
        }
        else
        {
            state.primary_graph.remove_edge(source, target);
        }
        std::cout << "Ребро '" << source << " -> " << target << "' удалено.\n";
    }

    void handle_inspect(const GraphCliState &state)
    {
        const std::string vertex = prompt_line("Вершина для анализа");
        if (!state.primary_graph.has_vertex(vertex))
        {
            std::cout << "Вершина '" << vertex << "' отсутствует.\n";
            return;
        }
        std::cout << "out_degree=" << state.primary_graph.out_degree(vertex)
                  << ", in_degree=" << state.primary_graph.in_degree(vertex)
                  << ", vertex_degree=" << state.primary_graph.vertex_degree(vertex) << "\n";

        const std::string target = prompt_line("Вторая вершина для проверки ребра (Enter — пропуск)");
        if (!target.empty())
        {
            if (state.primary_graph.has_edge(vertex, target))
            {
                std::cout << "Ребро существует, edge_degree="
                          << state.primary_graph.edge_degree(vertex, target) << "\n";
            }
            else
            {
                std::cout << "Ребро отсутствует.\n";
            }
        }
    }

    void handle_traverse_graph(const GraphCliState &state)
    {
        std::cout << "Вершины: ";
        std::for_each(state.primary_graph.cbegin(), state.primary_graph.cend(),
                      [](const std::string &vertex)
                      { std::cout << vertex << " "; });
        std::cout << "\nВершины (обратно): ";
        std::for_each(state.primary_graph.crbegin(), state.primary_graph.crend(),
                      [](const std::string &vertex)
                      { std::cout << vertex << " "; });
        std::cout << "\nРёбра: ";
        std::for_each(state.primary_graph.edges_cbegin(), state.primary_graph.edges_cend(),
                      [](const std::pair<std::string, std::string> &edge)
                      {
                          std::cout << "(" << edge.first << " -> " << edge.second << ") ";
                      });
        std::cout << "\nРёбра (обратно): ";
        std::for_each(state.primary_graph.edges_crbegin(), state.primary_graph.edges_crend(),
                      [](const std::pair<std::string, std::string> &edge)
                      {
                          std::cout << "(" << edge.first << " -> " << edge.second << ") ";
                      });
        std::cout << "\n";
    }

    void handle_traverse_neighborhood(const GraphCliState &state)
    {
        const std::string vertex = prompt_line("Вершина для просмотра инцидентности и смежности");
        std::cout << "Инцидентные рёбра: ";
        std::for_each(state.primary_graph.incident_edges_cbegin(vertex),
                      state.primary_graph.incident_edges_cend(vertex),
                      [](const std::pair<std::string, std::string> &edge)
                      {
                          std::cout << "(" << edge.first << " -> " << edge.second << ") ";
                      });
        std::cout << "\nСмежные вершины: ";
        std::for_each(state.primary_graph.adjacent_vertices_cbegin(vertex),
                      state.primary_graph.adjacent_vertices_cend(vertex),
                      [](const std::string &neighbor)
                      { std::cout << neighbor << " "; });
        std::cout << "\nСмежные вершины (обратно): ";
        std::for_each(state.primary_graph.adjacent_vertices_crbegin(vertex),
                      state.primary_graph.adjacent_vertices_crend(vertex),
                      [](const std::string &neighbor)
                      { std::cout << neighbor << " "; });
        std::cout << "\n";
    }

    void handle_compare_and_copy(GraphCliState &state)
    {
        std::cout << "A == B: " << (state.primary_graph == state.secondary_graph)
                  << " | A != B: " << (state.primary_graph != state.secondary_graph)
                  << " | A < B: " << (state.primary_graph < state.secondary_graph)
                  << " | A > B: " << (state.primary_graph > state.secondary_graph) << "\n";
        const int action = prompt_int("1 - B = A, 2 - очистить A, 0 - ничего", 0);
        if (action == 1)
        {
            state.secondary_graph = state.primary_graph;
        }
        else if (action == 2)
        {
            state.primary_graph.clear();
        }
    }

    void print_menu()
    {
        std::cout << "1. Вывести граф (operator<<)\n"
                  << "2. Восстановить демонстрационный граф\n"
                  << "3. Добавить вершину\n"
                  << "4. Удалить вершину\n"
                  << "5. Добавить ребро\n"
                  << "6. Удалить ребро\n"
                  << "7. Наличие и степени вершины / ребра\n"
                  << "8. Прямой и обратный обход вершин и рёбер\n"
                  << "9. Инцидентные рёбра и смежные вершины\n"
                  << "10. Сравнить / скопировать / очистить\n"
                  << "0. Выход\n";
    }

} // namespace

int main()
{
    GraphCliState state;
    populate_demo_graphs(state);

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
            switch (choice)
            {
            case 1:
                handle_print_graph(state.primary_graph);
                break;
            case 2:
                populate_demo_graphs(state);
                break;
            case 3:
                handle_add_vertex(state);
                break;
            case 4:
                handle_remove_vertex(state);
                break;
            case 5:
                handle_add_edge(state);
                break;
            case 6:
                handle_remove_edge(state);
                break;
            case 7:
                handle_inspect(state);
                break;
            case 8:
                handle_traverse_graph(state);
                break;
            case 9:
                handle_traverse_neighborhood(state);
                break;
            case 10:
                handle_compare_and_copy(state);
                break;
            default:
                std::cout << "Неизвестный пункт меню.\n";
                break;
            }
        }
        catch (const std::exception &ex)
        {
            std::cout << "Ошибка: " << ex.what() << "\n";
        }
    }

    return 0;
}
