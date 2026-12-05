#pragma once

#include <cstddef>
#include <iosfwd>
#include <iterator>
#include <list>
#include <string>
#include <utility>

/**
 * @brief Шаблон контейнера «Ориентированный граф» на основе ортогонального списка смежности.
 *
 * Каждая вершина хранит списки исходящих и входящих рёбер (строка и столбец),
 * а каждый узел ребра связан одновременно с вершиной-источником и вершиной-приёмником.
 *
 * @tparam T Тип значения, хранимого в вершинах графа.
 */
template <typename T>
class DirectedGraph {
private:
    struct EdgeNode;

    struct VertexNode {
        T value;
        std::list<EdgeNode*> out_edges;
        std::list<EdgeNode*> in_edges;

        explicit VertexNode(const T& val);
    };

    struct EdgeNode {
        VertexNode* from = nullptr;
        VertexNode* to = nullptr;
        std::pair<T, T> value;
        typename std::list<EdgeNode>::iterator list_pos;

        EdgeNode(VertexNode* source, VertexNode* target);
    };

public:
    using value_type = T;
    using reference = const T&;
    using const_reference = const T&;
    using pointer = const T*;
    using const_pointer = const T*;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using edge_type = std::pair<T, T>;

    /**
     * @brief Двунаправленный итератор по списку вершин или рёбер графа.
     */
    template <typename Node, typename Value>
    class ListIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = Value;
        using difference_type = std::ptrdiff_t;
        using pointer = const Value*;
        using reference = const Value&;

        ListIterator() = default;

        reference operator*() const;
        pointer operator->() const;
        ListIterator& operator++();
        ListIterator operator++(int);
        ListIterator& operator--();
        ListIterator operator--(int);
        bool operator==(const ListIterator& other) const noexcept;
        bool operator!=(const ListIterator& other) const noexcept;

    private:
        ListIterator(const DirectedGraph* graph, const std::list<Node>* list,
                     typename std::list<Node>::const_iterator it) noexcept;

        const DirectedGraph* graph_ = nullptr;
        const std::list<Node>* list_ = nullptr;
        typename std::list<Node>::const_iterator it_;

        friend class DirectedGraph<T>;
    };

    /**
     * @brief Двунаправленный итератор по инцидентным рёбрам или смежным вершинам.
     */
    template <typename Value, bool IsAdjacent>
    class IncidentIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = Value;
        using difference_type = std::ptrdiff_t;
        using pointer = const Value*;
        using reference = const Value&;

        IncidentIterator() = default;

        reference operator*() const;
        pointer operator->() const;
        IncidentIterator& operator++();
        IncidentIterator operator++(int);
        IncidentIterator& operator--();
        IncidentIterator operator--(int);
        bool operator==(const IncidentIterator& other) const noexcept;
        bool operator!=(const IncidentIterator& other) const noexcept;

    private:
        IncidentIterator(const DirectedGraph* graph, const VertexNode* anchor,
                         bool in_incoming, typename std::list<EdgeNode*>::const_iterator it) noexcept;

        const DirectedGraph* graph_ = nullptr;
        const VertexNode* anchor_ = nullptr;
        bool in_incoming_ = false;
        typename std::list<EdgeNode*>::const_iterator it_;

        friend class DirectedGraph<T>;
    };

    using iterator = ListIterator<VertexNode, T>;
    using const_iterator = iterator;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    using edge_iterator = ListIterator<EdgeNode, std::pair<T, T>>;
    using const_edge_iterator = edge_iterator;
    using reverse_edge_iterator = std::reverse_iterator<edge_iterator>;
    using const_reverse_edge_iterator = std::reverse_iterator<const_edge_iterator>;

    using incident_edge_iterator = IncidentIterator<std::pair<T, T>, false>;
    using const_incident_edge_iterator = incident_edge_iterator;
    using reverse_incident_edge_iterator = std::reverse_iterator<incident_edge_iterator>;
    using const_reverse_incident_edge_iterator = std::reverse_iterator<const_incident_edge_iterator>;

    using adjacent_vertex_iterator = IncidentIterator<T, true>;
    using const_adjacent_vertex_iterator = adjacent_vertex_iterator;
    using reverse_adjacent_vertex_iterator = std::reverse_iterator<adjacent_vertex_iterator>;
    using const_reverse_adjacent_vertex_iterator = std::reverse_iterator<const_adjacent_vertex_iterator>;

    DirectedGraph() = default;
    DirectedGraph(const DirectedGraph& other);
    DirectedGraph(DirectedGraph&& other) noexcept = default;
    ~DirectedGraph();

    DirectedGraph& operator=(const DirectedGraph& other);
    DirectedGraph& operator=(DirectedGraph&& other) noexcept;

    bool empty() const noexcept;
    size_type vertex_count() const noexcept;
    size_type edge_count() const noexcept;
    void clear() noexcept;

    bool has_vertex(const T& value) const;
    bool has_edge(const T& from, const T& to) const;

    size_type out_degree(const T& vertex) const;
    size_type in_degree(const T& vertex) const;
    size_type vertex_degree(const T& vertex) const;
    size_type edge_degree(const T& from, const T& to) const;

    iterator find_vertex(const T& value) const;
    edge_iterator find_edge(const T& from, const T& to) const;

    iterator add_vertex(const T& value);
    edge_iterator add_edge(const T& from, const T& to);
    void remove_vertex(const T& value);
    void remove_edge(const T& from, const T& to);
    iterator remove_vertex(iterator position);
    edge_iterator remove_edge(edge_iterator position);

    bool operator==(const DirectedGraph& other) const;
    bool operator!=(const DirectedGraph& other) const;
    bool operator<(const DirectedGraph& other) const;
    bool operator>(const DirectedGraph& other) const;
    bool operator<=(const DirectedGraph& other) const;
    bool operator>=(const DirectedGraph& other) const;

    iterator begin() const noexcept;
    iterator end() const noexcept;
    const_iterator cbegin() const noexcept;
    const_iterator cend() const noexcept;
    reverse_iterator rbegin() const noexcept;
    reverse_iterator rend() const noexcept;
    const_reverse_iterator crbegin() const noexcept;
    const_reverse_iterator crend() const noexcept;

    edge_iterator edges_begin() const noexcept;
    edge_iterator edges_end() const noexcept;
    const_edge_iterator edges_cbegin() const noexcept;
    const_edge_iterator edges_cend() const noexcept;
    reverse_edge_iterator edges_rbegin() const noexcept;
    reverse_edge_iterator edges_rend() const noexcept;
    const_reverse_edge_iterator edges_crbegin() const noexcept;
    const_reverse_edge_iterator edges_crend() const noexcept;

    incident_edge_iterator incident_edges_begin(const T& vertex) const;
    incident_edge_iterator incident_edges_end(const T& vertex) const;
    const_incident_edge_iterator incident_edges_cbegin(const T& vertex) const;
    const_incident_edge_iterator incident_edges_cend(const T& vertex) const;
    reverse_incident_edge_iterator incident_edges_rbegin(const T& vertex) const;
    reverse_incident_edge_iterator incident_edges_rend(const T& vertex) const;
    const_reverse_incident_edge_iterator incident_edges_crbegin(const T& vertex) const;
    const_reverse_incident_edge_iterator incident_edges_crend(const T& vertex) const;

    adjacent_vertex_iterator adjacent_vertices_begin(const T& vertex) const;
    adjacent_vertex_iterator adjacent_vertices_end(const T& vertex) const;
    const_adjacent_vertex_iterator adjacent_vertices_cbegin(const T& vertex) const;
    const_adjacent_vertex_iterator adjacent_vertices_cend(const T& vertex) const;
    reverse_adjacent_vertex_iterator adjacent_vertices_rbegin(const T& vertex) const;
    reverse_adjacent_vertex_iterator adjacent_vertices_rend(const T& vertex) const;
    const_reverse_adjacent_vertex_iterator adjacent_vertices_crbegin(const T& vertex) const;
    const_reverse_adjacent_vertex_iterator adjacent_vertices_crend(const T& vertex) const;

    std::string to_string() const;

private:
    VertexNode* find_vertex_node(const T& value) const;
    VertexNode* require_vertex(const T& value) const;
    EdgeNode* find_edge_node(const VertexNode* from, const VertexNode* to) const;
    void erase_edge_node(EdgeNode* edge) noexcept;

    static bool should_skip_incoming(const DirectedGraph* graph, const VertexNode* anchor,
                                     const EdgeNode* edge, bool deduplicate_mutual) noexcept;
    static void skip_incoming_forward(const DirectedGraph* graph, const VertexNode* anchor,
                                      typename std::list<EdgeNode*>::const_iterator& it,
                                      bool deduplicate_mutual) noexcept;
    static void step_incident_forward(const DirectedGraph* graph, const VertexNode* anchor,
                                      bool& in_incoming,
                                      typename std::list<EdgeNode*>::const_iterator& it,
                                      bool deduplicate_mutual);
    static void step_incident_backward(const DirectedGraph* graph, const VertexNode* anchor,
                                       bool& in_incoming,
                                       typename std::list<EdgeNode*>::const_iterator& it,
                                       bool deduplicate_mutual);

    std::list<VertexNode> vertices_;
    std::list<EdgeNode> edges_;
};

template <typename T>
std::ostream& operator<<(std::ostream& out, const DirectedGraph<T>& graph);

#include "../src/DirectedGraph.tpp"
